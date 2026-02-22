#include "context/scontext.h"
#include <iostream>
#include "Coroutine.h"

scontext_t main_ctx;
thread_local scontext_t* current_ctx = nullptr;

int main()
{
	std::cout << "Main start\n";

	Coroutine coro1([&coro1]() {
	std::cout << "Coroutine 1 start\n";
	coro1.yield(); // Now coro1 is known and can be used here
	std::cout << "Coroutine 1 end\n";
});

	coro1.run();
	std::cout << "Coroutine 1 yield\n";

	Coroutine coro2([&coro2]() {
	std::cout << "Coroutine 2 start\n";
	coro2.yield();
	std::cout << "Coroutine 2 end\n";
});

	coro2.run();
	std::cout << "Coroutine 2 yield\n";
	coro1.run();
	coro2.run();

	std::cout << "Main end\n";
	return 0;
}