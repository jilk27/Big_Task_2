// Big_Task2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <boost/asio.hpp>
#include "server.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>


int main() {
	try {
		boost::asio::io_context io_context;
		strand = std::make_shared<boost::asio::strand<boost::asio::io_context::executor_type>>(io_context.get_executor());
		Server server(io_context, 12345);
		std::vector<std::thread> threads;
		const int num_threads = 4; 
		for (int i = 0; i < num_threads; ++i) {
			threads.emplace_back([&io_context]() {
				io_context.run();
				});
		}
		for (auto& t : threads) {
			t.join();
		}
	}
	catch (std::exception& e) {
		std::cerr << "Ошибка: " << e.what() << "\n";
	}
	return 0;
}

