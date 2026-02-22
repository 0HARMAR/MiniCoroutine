#ifndef SCORO_H
#define SCORO_H

#include <functional>
#include <queue>
#include <memory>
#include "context/scontext.h"
#include "scoro_state.h"

class Coroutine {
public:
	using Task = std::function<void()>;

	explicit Coroutine(Task task)
		: task_(std::move(task)), state_(CoroutineState::NEW)
	{
		makecontext(&ctx_, task_, 1024 * 1024);
	}

	void run();
	void yield();

	CoroutineState state() const { return state_; }

private:
	scontext_t ctx_;
	Task task_;
	CoroutineState state_;
};

#endif // SCORO_H
