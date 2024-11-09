#include <crow.h>
#include "api.h"
#include <zmq.hpp>
#include <string>
#include <iostream>

// Function to push a message to the ZMQ socket
void push_to_queue(zmq::socket_t& socket, const std::string& message) {
    zmq::message_t zmq_message(message.size());
    memcpy(zmq_message.data(), message.data(), message.size());
    socket.send(zmq_message, zmq::send_flags::none);
}

// Function to start the REST API server
void start_rest_api(zmq::socket_t& socket) {
    crow::SimpleApp app;


    // Endpoint to create a new shopping list
    CROW_ROUTE(app, "/create_list").methods("POST"_method)([&socket](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "Invalid JSON");
        }
        
        std::string list_name = body["name"].s();
        std::string list_id = "unique_list_id"; // Generate or retrieve a unique ID

        // Format message for ZMQ queue
        std::string message = "CREATE_LIST|" + list_id + "|" + list_name;

        // Push message to queue
        push_to_queue(socket, message);

        // Respond to client
        crow::json::wvalue response;
        response["status"] = "List created";
        response["list_id"] = list_id;
        return crow::response(200, response);
    });



    // Endpoint to add an item to a list
    CROW_ROUTE(app, "/add_item").methods("POST"_method)([&socket](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "Invalid JSON");
        }

        std::string list_id = body["list_id"].s();
        std::string item_name = body["item_name"].s();

        // Format message for ZMQ queue
        std::string message = "ADD_ITEM|" + list_id + "|" + item_name;

        // Push message to queue
        push_to_queue(socket, message);

        // Respond to client
        crow::json::wvalue response;
        response["status"] = "Item added";
        response["item_name"] = item_name;
        return crow::response(200, response);
    });



    // Endpoint to delete an item from a list
    CROW_ROUTE(app, "/delete_item").methods("POST"_method)([&socket](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "Invalid JSON");
        }

        std::string list_id = body["list_id"].s();
        std::string item_name = body["item_name"].s();

        // Format message for ZMQ queue
        std::string message = "DELETE_ITEM|" + list_id + "|" + item_name;

        // Push message to queue
        push_to_queue(socket, message);

        // Respond to client
        crow::json::wvalue response;
        response["status"] = "Item deleted";
        response["item_name"] = item_name;
        return crow::response(200, response);
    });

    // Start the Crow server on port 18080
    app.port(18080).multithreaded().run();
}
