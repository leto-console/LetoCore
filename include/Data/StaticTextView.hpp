/**
 * @file StaticTextView.hpp
 * @date Mar 15, 2026
 * @author Rakhimov T.
 */

#ifndef INC_DATA_STATIC_TEXT_VIEW_HPP_
#define INC_DATA_STATIC_TEXT_VIEW_HPP_

#include <Data/StaticText.hpp>

class StaticTextView
{
protected:
	const char* begin_ptr{ nullptr };
	size_t capacity{ };

	constexpr StaticTextView(const char* text, size_t capacity) noexcept 
		: begin_ptr{ text }, capacity{ capacity } { }

public:
	constexpr StaticTextView() noexcept = default;
	constexpr StaticTextView(const StaticTextView& text) noexcept = default;

	template <size_t Capacity>
	constexpr StaticTextView(const StaticText<Capacity>& text) noexcept 
		: begin_ptr{ text.begin() }, capacity{ text.Capacity() } { }

	constexpr StaticTextView(const char* text) noexcept 
		: begin_ptr{ text }, capacity{ constexpr_string::strlen(text) } { }
	
	constexpr const char* ConstChar() const noexcept { return begin_ptr; }

	constexpr bool Empty() const noexcept { return TextLength() == 0; }

	constexpr operator bool() const noexcept { return !Empty(); }

	// Возвращает view на подстроку [pos, pos + count).
	// Если pos >= TextLength() — возвращается пустой view.
	// Если count == npos (по умолчанию) — берётся остаток строки.
	constexpr StaticTextView substr(size_t pos = 0, 
									size_t count = static_cast<size_t>(-1)) const noexcept
	{
		if (!begin_ptr) 
			return {};

		const size_t len = TextLength();

		// Позиция за пределами строки — пустой view в её конце
		if (pos >= len)
			return { begin_ptr + len, 0 };

		const size_t available = len - pos;
		const size_t take = (count < available) ? count : available;

		return { begin_ptr + pos, take };
	}

	constexpr bool operator==(StaticTextView other) const
	{
		const size_t len = TextLength();
		if (len != other.TextLength()) return false;
		return constexpr_string::strncmp(begin_ptr, other.begin_ptr, len) == 0;
	}
	
	constexpr bool operator!=(StaticTextView other) const { return !operator==(other); }

	constexpr StaticTextView& operator=(StaticTextView other) 
	{ 
		begin_ptr = other.begin_ptr; 
		capacity = other.capacity;
		return *this;
	}

	// Размер строки (без нулей)
	constexpr size_t TextLength() const noexcept { return constexpr_string::strnlen(begin_ptr, capacity); }

	// Запас по символам (без последнего нуля)
	constexpr size_t Capacity() const noexcept { return capacity; }

	constexpr const char& operator[](size_t index) const noexcept { return begin_ptr[index]; }

	// Для чтения (const-контекст): for (const char& c : myText)
	constexpr const char* begin() const noexcept { return begin_ptr; }
	constexpr const char* end() const noexcept { return begin_ptr + TextLength(); }
};

struct StaticTextViewIterator : public StaticTextView
{
	constexpr StaticTextViewIterator() noexcept = default;

	constexpr StaticTextViewIterator(const StaticTextView& text) noexcept 
		: StaticTextView{ text } { }

	template <size_t Capacity>
	constexpr StaticTextViewIterator(const StaticText<Capacity>& text) noexcept 
		: StaticTextView{ text } { }

	constexpr StaticTextViewIterator(const char* text) noexcept 
		: StaticTextView{ text } { }

	// ++iter
	void operator++()
	{
		if (capacity && begin_ptr)
		{
			//if (*begin_ptr == 208 || *begin_ptr == 209)
			//	++begin_ptr;
			++begin_ptr;
			--capacity;
		}
	}

	// iter++
	void operator++(int)
	{
		operator++();
	}

	// iter += value
	void operator+=(uint32_t step)
	{
		while(step--) operator++();
	}

	// iter + value
	StaticTextViewIterator operator+(uint32_t step)
	{
		StaticTextViewIterator copy = *this;
		while(step--) copy.operator++();
		return copy;
	}
};

#endif