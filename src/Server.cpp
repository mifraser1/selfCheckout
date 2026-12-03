#include "crow_all.h"
#include "Server.h"
#include "Catalog.h"
#include "CashPayment.h"
#include "Transaction.h"
#include "Ledger.h"
#include "MockScale.h"
#include <algorithm>
#include <fstream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

static std::string readFile(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        return "<h1>Error: Could not open " + path + "</h1>";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

static crow::json::wvalue errorResponse(const std::string &message)
{
    crow::json::wvalue result;
    result["success"] = false;
    result["error"] = message;
    return result;
}

static crow::json::wvalue cartResponse(const Transaction &tx, const std::string &state)
{
    crow::json::wvalue result;
    crow::json::wvalue::list items;
    for (const auto &item : tx.getItems())
    {
        const auto &product = item->getProduct();
        crow::json::wvalue row;
        row["id"] = product.itemID;
        row["name"] = product.name;
        row["pricingType"] = product.pricingType == PricingType::PerUnit ? "unit" : "weight";
        row["quantity"] = product.pricingType == PricingType::PerUnit ? static_cast<double>(item->getAmount()) : item->getWeight();
        row["price"] = item->getBasePrice();
        items.emplace_back(std::move(row));
    }

    result["items"] = std::move(items);
    result["subtotal"] = tx.getSubtotal();
    result["tax"] = tx.getTaxTotal();
    result["total"] = tx.getTotal();
    result["state"] = state;
    return result;
}

void runServer(Ledger &ledger, MockScale &scale)
{
    crow::SimpleApp app;
    std::mutex transactionMutex;
    auto transaction = std::make_unique<Transaction>();
    bool finished = false;
    bool cancelled = false;

    CROW_ROUTE(app, "/")([] { return readFile(std::string(FRONTEND_DIR) + "/index.html"); });
    CROW_ROUTE(app, "/css/selfCheckoutStyles.css")([] {
        return readFile(std::string(FRONTEND_DIR) + "/css/selfCheckoutStyles.css");
    });

    CROW_ROUTE(app, "/api/products")([] {
        crow::json::wvalue result;
        crow::json::wvalue::list products;
        std::vector<const ProductRecord *> sortedProducts;
        for (const auto &entry : getCatalogProducts())
        {
            sortedProducts.push_back(&entry.second);
        }
        std::sort(sortedProducts.begin(), sortedProducts.end(), [](const ProductRecord *left, const ProductRecord *right) {
            return left->itemID < right->itemID;
        });

        for (const ProductRecord *product : sortedProducts)
        {
            crow::json::wvalue row;
            row["id"] = product->itemID;
            row["name"] = product->name;
            row["price"] = product->price;
            row["pricingType"] = product->pricingType == PricingType::PerUnit ? "unit" : "weight";
            row["ageRestricted"] = product->isAgeRestricted;
            products.emplace_back(std::move(row));
        }
        result["products"] = std::move(products);
        return result;
    });

    CROW_ROUTE(app, "/api/scan").methods("POST"_method)([&transaction, &finished, &cancelled, &transactionMutex](const crow::request &req) {
        auto body = crow::json::load(req.body);
        if (!body || !body.has("id"))
        {
            return errorResponse("A valid product id is required.");
        }

        std::lock_guard<std::mutex> lock(transactionMutex);
        if (finished || cancelled)
        {
            return errorResponse("This transaction has ended. Start a new checkout to scan more items.");
        }

        try
        {
            const ProductRecord &product = getProductById(body["id"].i());
            const std::int64_t amount = product.pricingType == PricingType::PerUnit ? 1 : 0;
            const double weight = product.pricingType == PricingType::PerWeight ? 1.0 : 0.0;
            const Result scanResult = transaction->addItem(product, amount, weight);
            if (scanResult == Result::OverrideRequired)
            {
                return errorResponse("Employee approval is required for this item.");
            }
            if (scanResult != Result::Success)
            {
                return errorResponse("This item cannot be added in the current transaction state.");
            }
            return cartResponse(*transaction, "scanning");
        }
        catch (const std::exception &error)
        {
            return errorResponse(error.what());
        }
    });

    CROW_ROUTE(app, "/api/cart")([&transaction, &finished, &cancelled, &transactionMutex] {
        std::lock_guard<std::mutex> lock(transactionMutex);
        const std::string state = finished ? "completed" : cancelled ? "cancelled" : "scanning";
        return cartResponse(*transaction, state);
    });

    CROW_ROUTE(app, "/api/finish").methods("POST"_method)([&transaction, &ledger, &finished, &cancelled, &transactionMutex] {
        std::lock_guard<std::mutex> lock(transactionMutex);
        if (finished || cancelled)
        {
            return errorResponse("This transaction has already ended.");
        }
        if (transaction->getItems().empty())
        {
            return errorResponse("Scan at least one item before finishing.");
        }

        try
        {
            transaction->setPaymentStrategy(std::make_unique<CashPayment>());
            if (transaction->finishScanning() != Result::Success || transaction->processPayment(ledger) != Result::Success ||
                transaction->processPayment(ledger) != Result::Success)
            {
                return errorResponse("The transaction could not be completed.");
            }
        }
        catch (const std::exception &error)
        {
            return errorResponse(error.what());
        }

        finished = true;
        return cartResponse(*transaction, "completed");
    });

    CROW_ROUTE(app, "/api/cancel").methods("POST"_method)([&transaction, &finished, &cancelled, &transactionMutex] {
        std::lock_guard<std::mutex> lock(transactionMutex);
        if (finished || cancelled)
        {
            return errorResponse("This transaction has already ended.");
        }
        if (transaction->cancel() != Result::Success)
        {
            return errorResponse("The transaction could not be cancelled.");
        }
        cancelled = true;
        return cartResponse(*transaction, "cancelled");
    });

    CROW_ROUTE(app, "/api/new").methods("POST"_method)([&transaction, &finished, &cancelled, &transactionMutex] {
        std::lock_guard<std::mutex> lock(transactionMutex);
        if (!finished && !cancelled)
        {
            return errorResponse("Finish or cancel the current transaction before starting another.");
        }

        transaction = std::make_unique<Transaction>();
        finished = false;
        cancelled = false;
        return cartResponse(*transaction, "scanning");
    });

    app.port(8080).multithreaded().run();
}
