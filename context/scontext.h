#ifndef SCONTEXT_H
#define SCONTEXT_H

#include <stdint.h>
#include <functional>
#include <cstddef>

constexpr size_t DEFAULT_STACK_SIZE = 64 * 1024;
typedef struct mscontext {
	uint64_t rbx;
	uint64_t rbp;
	uint64_t r12;
	uint64_t r13;
	uint64_t r14;
	uint64_t r15;
	uint64_t rsp;
	uint64_t rip;
} mscontext_t;

typedef struct scontext {
	mscontext_t mctx;

	void* stack_ptr;          // stack base (heap)
	size_t stack_size;

	std::function<void()> entry;  // coroutine body
} scontext_t;

extern scontext_t main_ctx;

void swapcontext(scontext_t* cur, scontext_t* next);
void makecontext(scontext_t* ctx,
				 std::function<void()> func,
				 size_t stack_size);

static void scontext_trampoline()
{
	// 当前正在运行的 context
	// 你一般会通过 TLS / 全局 current_ctx 来拿
	extern thread_local scontext_t* current_ctx;

	current_ctx->entry();

	swapcontext(current_ctx, &main_ctx);
}

#endif // SCONTEXT_H
