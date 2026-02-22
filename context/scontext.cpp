#include "scontext.h"

void swapcontext(scontext_t* cur, scontext_t* next)
{
	__asm__ __volatile__ (
		// save callee-save register to cur->mctx
		"movq %%rbx, 0(%0)\n\t"
		"movq %%rbp, 8(%0)\n\t"
		"movq %%r12, 16(%0)\n\t"
		"movq %%r13, 24(%0)\n\t"
		"movq %%r14, 32(%0)\n\t"
		"movq %%r15, 40(%0)\n\t"
		"movq %%rsp, 48(%0)\n\t"
		"leaq 1f(%%rip), %%rax\n\t"
		"movq %%rax, 56(%0)\n\t"

		// resume next->mctx
		"movq 0(%1), %%rbx\n\t"
		"movq 8(%1), %%rbp\n\t"
		"movq 16(%1), %%r12\n\t"
		"movq 24(%1), %%r13\n\t"
		"movq 32(%1), %%r14\n\t"
		"movq 40(%1), %%r15\n\t"
		"movq 48(%1), %%rsp\n\t"
		"jmp *56(%1)\n\t"
		"1:\n\t"
		:
		: "r" (&cur->mctx), "r" (&next->mctx)
		: "rax", "memory"
	);
}

void getcontext(scontext_t* ctx)
{
	// pass. in this demo swapcontext is enough
}

void makecontext(scontext_t* ctx,
				 std::function<void()> func,
				 size_t stack_size)
{
	if (stack_size == 0)
		stack_size = DEFAULT_STACK_SIZE;

	ctx->stack_size = stack_size;
	ctx->stack_ptr = ::operator new(stack_size); // heap stack
	ctx->entry = std::move(func);

	// x86_64: stack grows downward
	uint64_t sp = (uint64_t)ctx->stack_ptr + ctx->stack_size;

	// System V ABI: 16-byte alignment before call
	sp &= ~0xFULL;

	ctx->mctx.rsp = sp;
	ctx->mctx.rip = (uint64_t)&scontext_trampoline;
}
