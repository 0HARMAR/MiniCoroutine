//
// Created by hemin on 2026/2/17.
//

#include "Coroutine.h"
extern scontext_t main_ctx;
extern thread_local scontext_t* current_ctx;
void Coroutine::run() {
	state_ = CoroutineState::RUNNING;
	current_ctx = &ctx_;
	swapcontext(&main_ctx, &ctx_);
}

void Coroutine::yield() {
	state_ = CoroutineState::SUSPENDED;
	current_ctx = &main_ctx;
	swapcontext(&ctx_, &main_ctx);
}
