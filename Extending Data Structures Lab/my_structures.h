#pragma once
#include <vector>
#include <stdexcept>
#include <cstddef>
#include <utility>

//1: Queue: FIFO
template <typename T>
class Queue {
public:
	Queue() : head_(0) {}

	//Enqueues at the back
	void push(const T& value) {
		data_.push_back(value);
	}

	void push(T&& value) {
		data_.push_back(std::move(value));
	}

	//Removes the Oldest item (front)
	void pop() {
		if (empty()) {
			throw std::out_of_range("Queue::pop on empty queue");
		}
		++head_;

		if (head_ > data_.size() / 2) {
			compact();
		}
	}

	//Accessing the oldest item
	T& front() {
		if (empty()) {
			throw std::out_of_range("Queue::front on empty queue");
		}
		return data_[head_];
	}

	const T& front() const {
		if (empty()) {
			throw std::out_of_range("Queue::front on empty queue");
		}
		return data_[head_];
	}

	bool empty() const {
		return head_ >= data_.size();
	}

	std::size_t size() const {
		return data_.size() - head_;
	}

	void clear() {
		data_.clear();
		head_ = 0;
	}

private:
	std::vector<T> data_;
	std::size_t head_;

	void compact() {
		data_.erase(data_.begin(), data_.begin() + static_cast<std::ptrdiff_t>(head_));
		head_ = 0;
	}
};


//2: Quack: Double-Ended Queue
template <typename T>
class Quack {
public:
	explicit Quack(std::size_t initial_capacity = 8)
		: buffer_(initial_capacity > 0 ? initial_capacity : 8), head_(0), count_(0) {}

	bool empty() const {
		return count_ == 0;
	}

	std::size_t size() const {
		return count_;
	}
	
	//Push Operations
	 
	//Adds to the front
	void push_front(const T& value) {
		grow_if_needed();
		head_ = (head_ + capacity() - 1) % capacity();
		buffer_[head_] = value;
		++count_;
	}

	void push_front(T&& value) {
		grow_if_needed();
		head_ = (head_ + capacity() - 1) % capacity();
		buffer_[head_] = std::move(value);
		++count_;
	}

	//Adds to the back
	void push_back(const T& value) {
		grow_if_needed();
		std::size_t tail_index = (head_ + count_) % capacity();
		buffer_[tail_index] = value;
		++count_;
	}

	void push_back(T&& value) {
		grow_if_needed();
		std::size_t tail_index = (head_ + count_) % capacity();
		buffer_[tail_index] = std::move(value);
		++count_;
	}


	//Pop Operations

	void pop_front() {
		if (empty()) {
			throw std::out_of_range("Quack:pop_front on empty double ended queue");
		}
		head_ = (head_ + 1) % capacity();
		--count_;
	}

	void pop_back() {
		if (empty()) {
			throw std::out_of_range("Quack::pop_back on empty double ended queue");
		}

		--count_;
	}

	//Accessing

	T& front() {
		if (empty()) {
			throw std::out_of_range("Quack::front on empty double ended queue");
		}
		return buffer_[head_];
	}

	const T& front() const {
		if (empty()) {
			throw std::out_of_range("Quack::front on empty double ended queue");
		}
		return buffer_[head_];
	}

	T& back() {
		if (empty()) {
			throw std::out_of_range("Quack::back on empty double ended queue");
		}
		std::size_t tail_index = (head_ + count_ - 1) % capacity();
		return buffer_[tail_index];
	}

	const T& back() const {
		if (empty()) {
			throw std::out_of_range("Quack::front on empty double ended queue");
		}
		std::size_t tail_index = (head_ + count_ - 1) % capacity();
		return buffer_[tail_index];
	}

	void clear() {
		head_ = 0;
		count_ = 0;
	}

private:
	std::vector<T> buffer_;
	std::size_t head_;
	std::size_t count_;

	std::size_t capacity() const {
		return buffer_.size();
	}

	void grow_if_needed() {
		if(count_ < capacity()) return;

		std::size_t new_cap = capacity() * 2;
		std::vector<T> new_buffer(new_cap);

		for (std::size_t i = 0; i < count_; ++i) {
			std::size_t old_index = (head_ + i) % capacity();
			new_buffer[i] = std::move(buffer_[old_index]);
		}

		buffer_.swap(new_buffer);
		head_ = 0;
	}
};