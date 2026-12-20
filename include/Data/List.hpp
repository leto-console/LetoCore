/**
 * @file ForwardList.hpp
 * @date Nov 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <cstddef>
#include <iterator>

#include <LetoAPI_V1/LetoAPI_V1.h>

#include "Iterators.hpp"
#include <Data/Range.hpp>

template <typename T>
class List
{
protected:
	struct Node
	{
		T value;
		Node* next = nullptr;
		Node* prev = nullptr;

		Node(const T& value) : value{ value }
		{ }
	};

public:

	class Iterator : public BidirectionalIterator<T, Iterator>
	{
		friend List;
	public:
		Iterator(Node* current, Node* tail = nullptr)
			: current{ current }, tail{ tail }
		{ }

		T& 			get_value() { return current->value; }
		T const& 	get_value() const { return current->value; }
		void 		next() const { current = current->next; }
		void 		prev() const { current = current ? current->prev : tail; }
		bool 		equal(const Iterator& iterator) const
		{
			return current == iterator.current;
		}

	protected:
		mutable Node* current = nullptr;
		Node* tail = nullptr;
	};

	class ConstIterator : public ConstBidirectionalIterator<T, ConstIterator>
	{
		friend List;
	public:
		ConstIterator(Node* current, Node* tail = nullptr)
			: current{ current }, tail{ tail }
		{ }
		ConstIterator(const Iterator& iterator)
			: current{ iterator.current }, tail{ iterator.tail }
		{ }

		T const& 	get_value() const { return current->value; }
		void 		next() const { current = current->next; }
		void 		prev() const { current = current ? current->prev : tail; }
		bool 		equal(const ConstIterator& iterator) const
		{
			return current == iterator.current;
		}

	protected:
		mutable Node* current = nullptr;
		Node* tail = nullptr;
	};

public:
	List(const LetoAllocator_V1* allocator = nullptr)
		: allocator{ allocator }
	{ }

	List(const List& other) : List{ other.allocator }
	{
		extend_back(other);
	}

	~List()
	{
		clear();
	}

	bool empty() const { return head == nullptr; }
	size_t size() const { return m_size; }

	void clear()
	{
		while (!empty()) pop_front();
	}

	void push_front(const T& value)
	{
		Node* node = create_node(value);
		if (!node) return;

		node->next = head;
        if (head) head->prev = node;
		head = node;
		if (!tail) tail = head;

		m_size++;
	}

	void push_back(const T& value)
	{
		Node* node = create_node(value);
		if (!node) return;

        node->prev = tail;
		if (tail) tail->next = node;
		tail = node;
		if (!head) head = tail;

		m_size++;
	}

	void pop_front()
	{
		if (!head) return;
		Node* next = head->next;
		delete_node(head);
        if (next) next->prev = nullptr;
		head = next;
		if (!head) tail = nullptr;

		m_size--;
	}

	void pop_back()
	{
        if (!tail) return;
		Node* prev = tail->prev;
		delete_node(tail);
        if (prev) prev->next = nullptr;
		tail = prev;
		if (!tail) head = nullptr;

		m_size--;
	}

	void remove(T value)
	{
		auto it = begin();
		while (it != end())
		{
			if (*it == value)
				erase(it);
			++it;
		}
	}

	/**
	* @brief Скопировать значение по индексу
	*/
	bool get(int32_t idx, T& value) const
	{
		Node* node = get_node(idx);
		if (!node) return false;
		value = node->value;
		return true;
	}

	/**
	* @brief Получить указатель на значение по индексу
	*/
	bool get(int32_t idx, const T*& value) const
	{
		Node* node = get_node(idx);
		if (!node) return false;
		value = &node->value;
		return true;
	}

	/**
	* @brief Получить указатель на значение по индексу
	*/
	bool get(int32_t idx, T*& value)
	{
		Node* node = get_node(idx);
		if (!node) return false;
		value = &node->value;
		return true;
	}

	void insert_after(ConstIterator iter, const T& value)
	{
		if (!iter.current) return;

		Node* node = create_node(value);
		if (!node) return;

		if (empty())
		{
			head = tail = node;
			m_size = 1;
			return;
		}

		node->next = iter.current->next;
        node->prev = iter.current;
        if (node->next) node->next->prev = node;
		iter.current->next = node;

		m_size++;
	}

	void erase(ConstIterator iter)
	{
		if (!iter.current) return;

		if (iter.current == head)
		{
			pop_front();
		}
		else if (iter.current == tail)
		{
			pop_back();
		}
		else
		{
			Node* left = iter.current->prev;
			Node* right = iter.current->next;

			if (left) left->next = right;
			if (right) right->prev = left;
			m_size--;
		}
	}

	void erase_after(ConstIterator iter)
	{
		if (!iter.current) return;

		Node* next = nullptr;
		if (iter.current->next)
		{
			if (iter.current->next == tail)
			{
				pop_back();
				return;
			}

			next = iter.current->next->next;
			iter.current->next = next;
			m_size--;
		}
	}

	Iterator begin() { return Iterator{ head, tail }; }
	Iterator end() { return Iterator{ nullptr, tail }; }

	ConstIterator begin() const { return ConstIterator{ head, tail }; }
	ConstIterator end() const { return ConstIterator{ nullptr, tail }; }

	ConstIterator cbegin() const { return begin(); }
	ConstIterator cend() const { return end(); }

	constexpr Range<std::reverse_iterator<Iterator>> reversed() noexcept
	{
		return Range<std::reverse_iterator<Iterator>>{
			std::make_reverse_iterator(end()),
			std::make_reverse_iterator(begin())
		};
	}

	constexpr Range<std::reverse_iterator<ConstIterator>> reversed() const noexcept
	{
		return Range<std::reverse_iterator<ConstIterator>>{
			std::make_reverse_iterator(end()),
			std::make_reverse_iterator(begin())
		};
	}

	/**
	* @brief Добавить значения источника в конец, сохраняя их порядок
	*/
	void extend_back(const List& other)
	{
		for (const T& val : other)
			push_back(val);
	}

	/**
	* @brief Добавить значения источника в начало
	*
	* push_front ставит каждый следующий элемент перед предыдущим, поэтому
	* значения источника оказываются в обратном порядке: (1, 2, 3) даёт
	* 3, 2, 1 перед прежними элементами.
	*/
	void extend_front(const List& other)
	{
		for (const T& val : other)
			push_front(val);
	}

	void init_allocator(const LetoAllocator_V1* allocator)
	{
		if (!this->allocator)
			this->allocator = allocator;
	}
	constexpr const LetoAllocator_V1* get_allocator() const { return allocator; }

protected:
	const LetoAllocator_V1* allocator = nullptr;

	Node* head = nullptr;
	Node* tail = nullptr;
	uint32_t m_size = 0;

	/**
	* @brief Получить ноду по индексу
	*/
	Node* get_node(int32_t idx) const
	{
		int32_t m_size = this->m_size;
		if (idx > m_size || idx < -m_size) return nullptr;
		if (idx < 0) idx += m_size;

		Node* node = head;
		for (; idx > 0; --idx) node = node->next;

		return node;
	}

	Node* create_node(const T& value)
	{
		// TODO: добавить в LetoAPI_V1_New.h
		if (!allocator) return nullptr;
		return new(allocator) Node{ value };
	}

	void delete_node(Node* node)
	{
		//std::cout << "delete node " << node->value << std::endl;
		if (!allocator) return;
		allocator->Free(node);
	}
};
