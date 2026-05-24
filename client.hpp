#pragma once
#include <boost/asio.hpp>

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>


using boost::asio::ip::tcp;

class Client : public std::enable_shared_from_this<Client> {
public:
	Client(boost::asio::io_context& io_context, const tcp::resolver::results_type& endpoints)
		: socket_(io_context) {
		do_connect(endpoints);
	}
	void send_message(const std::string& message);
private:
	void do_connect(const tcp::resolver::results_type& endpoints);
	void do_read();
	tcp::socket socket_;
	enum { max_length = 1024 };
	char data_[max_length];
};