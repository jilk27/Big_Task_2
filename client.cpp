#include <boost/asio.hpp>
#include "client.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>


void Client::do_connect(const tcp::resolver::results_type& endpoints) {
	auto self(shared_from_this());
	boost::asio::async_connect(socket_, endpoints,
		[this, self](boost::system::error_code ec, tcp::endpoint) {
			if (!ec) {
				std::cout << "Клиент подключился к серверу.\n";
			}
			else {
				std::cout << "Ошибка подключения: " << ec.message() << "\n";
			}
		});
}

void Client::send_message(const std::string& message) {
	auto self(shared_from_this());
	boost::asio::async_write(socket_, boost::asio::buffer(message),
		[this, self](boost::system::error_code ec, std::size_t /*length*/) {
			if (!ec) {
				std::cout << "Сообщение отправлено.\n";
				do_read(); 
			}
			else {
				std::cout << "Ошибка отправки: " << ec.message() << "\n";
			}
		});
}

void Client::do_read() {
	auto self(shared_from_this());
	socket_.async_read_some(boost::asio::buffer(data_, max_length),
		[this, self](boost::system::error_code ec, std::size_t length) {
			if (!ec) {
				std::cout << "Получено от сервера: " << std::string(data_, length) <<
					"\n";
			}
			else {
				std::cout << "Ошибка приёма: " << ec.message() << "\n";
			}
		});
}

int main() {
	try {
		boost::asio::io_context io_context;
		tcp::resolver resolver(io_context);
		auto endpoints = resolver.resolve("127.0.0.1", "12345");
		auto client = std::make_shared<Client>(io_context, endpoints);
		std::thread t([&io_context]() { io_context.run(); });
		std::string message;
		while (true) {
			std::cout << "Введите координаты (например, 55.75,37.61): ";
			std::getline(std::cin, message);
			if (message.empty())
				break;
			client->send_message(message);
			std::this_thread::sleep_for(std::chrono::seconds(1)); 
		}
		io_context.stop();
		t.join();
	}
	catch (std::exception& e) {
		std::cerr << "Ошибка: " << e.what() << "\n";
	}
	return 0;
}