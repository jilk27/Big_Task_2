#pragma once
#include <boost/asio.hpp>

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>


using boost::asio::ip::tcp;


class Session : public std::enable_shared_from_this<Session> {
public:
	Session(tcp::socket socket) : socket_(std::move(socket)) {}
	void start() {
		do_read();
	}
private:
	int global_message_count = 0;
	std::shared_ptr<boost::asio::strand<boost::asio::io_context::executor_type>> strand;

	void do_read() {
		auto self(shared_from_this());
		socket_.async_read_some(boost::asio::buffer(data_, max_length),
			boost::asio::bind_executor(*strand,
				[this, self](boost::system::error_code ec, std::size_t length) {
					if (!ec) {
						std::cout << "Получено сообщение: " << std::string(data_, length) <<
							"\n";
						++global_message_count;
						std::cout << "Общее количество сообщений :" << global_message_count << "\n";
						do_write(length);
					}
					else {
						std::cerr << "Ошибка записи: " << ec.message() << "\n";
					}
				}));
	}

	void do_write(std::size_t length) {
		auto self(shared_from_this());
		boost::asio::async_write(socket_, boost::asio::buffer(data_, length),
			boost::asio::bind_executor(*strand,
				[this, self](boost::system::error_code ec, std::size_t /*length*/) {
					if (!ec) {
						do_read(); 
					}
					else {
						std::cerr << "Ошибка записи: " << ec.message() << "\n";
					}
				}));
	}
	tcp::socket socket_;
	enum { max_length = 1024 };
	char data_[max_length];
};

class Server {
public:
	Server(boost::asio::io_context& io_context, short port)
		: acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {
		do_accept();
	}
private:
	void do_accept() {
		acceptor_.async_accept(
			boost::asio::make_strand(acceptor_.get_executor()),
			[this](boost::system::error_code ec, tcp::socket socket) {
				if (!ec) {
					std::make_shared<Session>(std::move(socket))->start();
				}
				do_accept(); 
			});
	}
	tcp::acceptor acceptor_;
};