// -*- coding: utf-8 -*-
// vim: set fileencoding=utf-8 :
// SPDX-License-Identifier: MIT
// ==================== LICENSE =====================
// © Copyright CMei Projects Team 2026.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
// Author Tips:
// 	1.\033(\x1b,\x1B)model only can running on UNIX-like system,
// 	or the Windows Terminal program.
// 	2.If you run \033 model on WIN32 System(cmd.exe,powershell,Windows 7 below) you
// 	maybe output monochrome only.
//
// 		Thanks For Using!
//
//
//
// 	Open Source : MIT
//


//head
#pragma message("(C) Copyright CMei Projects 2026.")
#pragma once
#ifndef CMEI_CTOOLS_HPP
#define CMEI_CTOOLS_HPP
#include <utility>
#include <iostream>
#include <cstddef>
#include <type_traits>
#include <cstdlib>
#include <vector>
#include <string>
#include <ctime>
#include <cmath>
#include <random>
#include <functional>
#include <unordered_map>
#include <string_view>
#include <cwchar>
#include <fstream>
#include <ostream>
#include <streambuf>
#include <stdexcept>
#include <filesystem>
#include <cstdio>
#include "lib/ctools_errors.hpp"

#ifdef _WIN32
	#ifndef NOMINMAX	// Preventing covert definition macro "max" and "min".
        #define NOMINMAX
        #define CTOOLS_UNDEF_NOMINMAX
    #endif	
	#include <io.h>
    #include <conio.h>
    #include <windows.h>
	#ifdef CTOOLS_UNDEF_NOMINMAX	// Prevent macro pollution.
		#undef NOMINMAX
		#undef CTOOLS_UNDEF_NOMINMAX
	#endif
	#define CTOOLS_IS_TTY(fd) _isatty(_fileno(fd))
#else
    #include <unistd.h>
    #include <termios.h>
	 #define CTOOLS_IS_TTY(fd) isatty(fileno(fd))
#endif

#ifdef _MSVC_LANG
	#define COMPILE_STD _MSVC_LANG
	#pragma message("MSVC Compatibility is a experimental function. Maybe unstable.")
#else
	#define COMPILE_STD __cplusplus
#endif

#define CTOOLS_VOID_MACRO 0

#if defined(_MSC_VER)
	// Leave blank: Dealing with parser bugs in MSVC.
    #define CTOOLS_DEPRECATED(msg) __declspec(deprecated(msg))
    #define CTOOLS_NODISCARD
	#define CTOOLS_NORETURN
#else
    #define CTOOLS_DEPRECATED(msg) [[deprecated(msg)]]
    #define CTOOLS_NODISCARD [[nodiscard]]
	#define CTOOLS_NORETURN [[noreturn]]
#endif

#if defined(__clang__)
	#define COMPILE_PLATFORM 2	// clang
#elif defined(__GNUC__)
	#define COMPILE_PLATFORM 1	// gcc, g++
#elif defined(_MSC_VER)
	#define COMPILE_PLATFORM 3	// MSVC
#else
	#define COMPILE_PLATFORM 4	// other
#endif

namespace ctools::enums
{
	enum class operation_system : unsigned char
	{
		OTHER = 0,
		WINDOWS_64 = 1,
		WINDOWS_32 = 2,
		LINUX = 3,
		MACOS = 4,
		IOS = 5,
		APPLE_TV = 6,
		APPLE_WATCH = 7,
		APPLE_SIMULATOR = 8
	};
}

#if defined(_WIN64)
	#define COMPILETIME_SYSTEM ctools::enums::operation_system::WINDOWS_64
#elif defined(_WIN32)
	#define COMPILETIME_SYSTEM ctools::enums::operation_system::WINDOWS_32
#elif defined(__linux__)
	#define COMPILETIME_SYSTEM ctools::enums::operation_system::LINUX
#elif defined(__APPLE__)
	#include <TargetConditionals.h>
	#if TARGET_OS_OSX
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::MACOS
	#elif TARGET_OS_SIMULATOR
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::APPLE_SIMULATOR
	#elif TARGET_OS_IOS
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::IOS
	#elif TARGET_OS_TV
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::APPLE_TV
	#elif TARGET_OS_WATCH
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::APPLE_WATCH
	#else
		#define COMPILETIME_SYSTEM ctools::enums::operation_system::OTHER
	#endif
#else
	#define COMPILETIME_SYSTEM ctools::enums::operation_system::OTHER
#endif

#if COMPILE_STD < 201703L
    #error "ctools requires C++17 or higher. Please add -std=c++17 to your compiler options or update your compiler."
#endif

#if COMPATIBILITY
	#pragma message("[WARNING] Compatibility Mode is opened. Please ONLY using it in old file.")
	namespace ctools
	{
		template <typename Type>
		CTOOLS_DEPRECATED("It too slow! Please use ctools::swap().")
		void Classic_Swap(Type &a, Type &b) noexcept
		{
			Type temp = a;
			a = b;
			b = temp;
		}
	}
#endif

#define CTOOLS_VERSION_STRING "Indev 26.11_03"
#define CTOOLS_VERSION_MAJOR 0
#define CTOOLS_VERSION_MINOR 26
#define CTOOLS_VERSION_PATCH 0x1103
#define CTOOLS_VERSION_HEX ((CTOOLS_VERSION_MAJOR << 16) | (CTOOLS_VERSION_MINOR << 8) | (CTOOLS_VERSION_PATCH & 0xFF))
#define MAKE_ERROR(code, msg) ctools::error(code, msg, __FILE__, __LINE__)

// const
namespace cconst
{
	constexpr long double PI = 3.1415926535897932384626433832795L;
	constexpr long double E = 2.7182818284590452353602874713527L;
	constexpr long double DEG_TO_RAD = PI / 180.0L;
	constexpr char UPPER_ALPHABET[] = {'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
	constexpr char LOWER_ALPHABET[] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
	constexpr char LOAD_PROGRESS_CHAR[] = {'|','/','-','\\','|'};
	inline constexpr char charset[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
}

// main
namespace ctools
{
	namespace io
	{
		class null_streambuf : public std::streambuf 
		{
			protected:
				int_type overflow(int_type c) override 
				{
					return traits_type::not_eof(c);
				}
		};
		inline null_streambuf null_buf;
		inline std::ostream devnull(&null_buf);
	}
	namespace status
	{
		inline errors now;
		inline void reset() {now = errors::SUCCESS;}
		inline errors get_success() {return now;}
	}
	namespace enums
	{
		enum class letters_class : unsigned char
		{
			LOWER = 1,
			UPPER = 2,
			UNKNOW = 0
		};
		enum class bswitch : bool
		{
			ON = true,
			OFF = false
		};
		enum class power_state : unsigned char 
		{
			ON,
			OFF,
			STANDBY
		};
		enum class yesno : bool
		{
			Y = true,
			N = false
		};
	}
	struct error
	{
		errors error_value = errors::GENERAL;
		std::string message;
		const char* file;
		int line;

		error(errors e = errors::GENERAL, std::string msg = "", const char* f = "", int l = 0)
			: error_value(e), message(std::move(msg)), file(f), line(l) {}
	};
	inline const char* error_to_string(errors code) noexcept
	{
		switch (code) 
		{
			case errors::SUCCESS:            return "SUCCESS";
			case errors::GENERAL:            return "GENERAL_ERROR";
			case errors::NULLPTR_ERR:        return "NULL_POINTER";
			case errors::FILE_IO:            return "FILE_IO_ERROR";
			case errors::OUT_OF_MEM:         return "OUT_OF_MEMORY";
			case errors::INVALID_OPERATION:  return "INVALID_OPERATION";
			case errors::SEGFAULT:           return "SEGMENTATION_FAULT";
			case errors::TLE:                return "TIME_LIMIT_EXCEEDED";
			case errors::UNDEFINE:           return "UNDEFINED_ERROR";
			case errors::INVALID_TYPE:       return "INVALID_TYPE";
			case errors::RE:                 return "RUNTIME_ERROR";
			case errors::ABORTED:            return "PROCESS_ABORTED";
			case errors::OOB:                return "OUT_OF_BOUNDS";
			case errors::TERMINATED:         return "TERMINATED";
			case errors::INVALID_VALUE: 	 return "INVALID_VALUE";
			case errors::CATAST_FAILURE:     return "CATASTROPHIC_FAILURE";
			case errors::ACCIDENTAL_DATA:    return "ACCIDENTAL_DATA";
			case errors::ENV_UNAPPLICABLE:   return "ENV_UNAPPLICABLE";
			default:                         return "UNKNOWN_ERROR";
		}
	}
	template <typename Type, std::size_t N>
	inline constexpr std::size_t arrvalue_cnt(const Type (&)[N]) noexcept
	{
		return N;
	}
	template <typename Type>
	void swap(Type &a, Type &b) noexcept(std::is_nothrow_move_constructible<Type>::value && std::is_nothrow_move_assignable<Type>::value)
	{
		Type temp = std::move(a);
	    a = std::move(b);
        b = std::move(temp);
	}
	template <typename Type, std::size_t N>
    void reset_array(Type (&arr)[N]) noexcept(std::is_nothrow_default_constructible_v<Type> && std::is_nothrow_assignable_v<Type&, Type>)
    {
        for (std::size_t i = 0; i < N; ++i) 
		{
            arr[i] = Type{};
        }
    }
    template <typename Type, std::size_t N, typename Typea>
    void fill_array(Type (&arr)[N], const Typea& value) noexcept(std::is_nothrow_assignable<Type&, Typea>::value)
    {
        for (std::size_t i = 0; i < N; ++i)
        {
            arr[i] = value;
        }
    }
	inline double percentage(double target){return target * 0.01;}
	inline double permillage(double target){return target * 0.001;}
    #ifndef _WIN32
	    inline void reset_console(bool reset_color_only = false)
	    {
	    	if(reset_color_only) std::cout << "\033[0m";
	    	else std::cout << "\033c";
	    }
	    inline void write_warning(const char output[], bool auto_endline = true)
	    {
	    	std::cout << "\033[33;1m[Warning]" << output;
	    	if(auto_endline) std::cout << '\n';
	    	reset_console(1);
	    }
	    inline void write_error(const char output[], bool auto_endline = true)
	    {
	    	std::cerr << "\033[31;1m[Error]" << output;
	    	if(auto_endline) std::cerr << '\n';
	    	reset_console(1);
	    }
		inline int openshell(bool clear_console = false, bool no_logo = true, bool new_window = false)
		{
			(void)no_logo;
			std::string cmd = "bash";
			if(clear_console) system("clear");
			if(new_window) 
			{
				cmd = "gnome-terminal -- bash";
			}
			return system(cmd.c_str());
		}
	#else
		inline void reset_console(bool reset_color_only = false)
	    {
	    	if(reset_color_only)
	    	{
	    		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                if (hConsole != INVALID_HANDLE_VALUE) 
				{
                    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
                }
	    	}
	    	else system("cls");
	    }
	    inline void write_warning(const char output[], bool auto_endline = true)
	    {
	    	std::cout << "[Warning]" << output;
	    	if(auto_endline) std::cout << '\n';
	    	std::cout.flush();
	    }
	    inline void write_error(const char output[], bool auto_endline = true)
	    {
	    	std::cerr << "[Error]" << output;
	    	if(auto_endline) std::cerr << '\n';
	    	std::cout.flush();
	    }
		inline int openshell(bool clear_console = false, bool no_logo = true, bool new_window = false)
		{
			if (clear_console) std::system("cls");
			std::string cmd = "powershell";
			if (no_logo) cmd += " -NoLogo";
			if (new_window) cmd = "start \"\" " + cmd;
			return std::system(cmd.c_str());
		}
    #endif
    template <typename Type>
    inline bool can_exactly_divisible(Type n, Type x) noexcept
    {
    	return n % x == 0;
    }
    template <typename Type>
    inline bool is_even(Type n) noexcept
    {
    	return n % 2 == 0;
    }
    template <typename Type>
    Type max(const Type &a, const Type &b) noexcept
    {
    	return a > b? a:b;
    }
    template <typename Type>
    Type min(const Type &a, const Type &b) noexcept
    {
		return a < b? a:b;
	}
	inline bool is_prime(long long n) noexcept
	{
		if(n < 2) return 0;
		if(n < 4) return 1;
		if(is_even(n) || n % 3 == 0) return 0;
		for (long long i = 5; i * i <= n; i += 6) 
		{
            if (n % i == 0 || n % (i + 2) == 0) 
			{
                return 0;
            }
        }
        return 1;
	}
	inline void print_progress_bar(double fraction, int bar_width = 50, std::ostream& os = std::cout, bool on_middle = false) 
	{
        if (fraction < 0) fraction = 0;
        if (fraction > 1) fraction = 1;
        int filled = static_cast<int>(fraction * bar_width);
        std::string bar(bar_width, ' ');
        for (int i = 0; i < filled; ++i)
		{
            bar[i] = '#';
        }
        std::string percent = std::to_string(static_cast<int>(fraction * 100)) + "%";
        int percent_len = static_cast<int>(percent.length());

        if (on_middle) 
		{
            int start = (bar_width - percent_len) / 2;
            if (start < 0) start = 0;
            for (int i = 0; i < percent_len && start + i < bar_width; ++i) 
			{
                bar[start + i] = percent[i];
            }
        }

        os << "\r[" << bar << "] ";
        if (!on_middle) os << percent;
        if (fraction >= 1.0) os << '\n';
        os.flush();
    }
	inline double sqrt(double x) 
	{
		if (x < 0) return -1.0;
		if (x == 0) return 0.0;
		double g = x;
		for (int i = 0; i < 64; ++i) 
		{
			double ng = 0.5 * (g + x / g);
			if (std::abs(ng - g) < 1e-15) return ng;
			g = ng;
		}
		return g;
	}
	inline constexpr long long pow_int(long long base, unsigned int exp) noexcept
	{
		long long result = 1;
		while (exp > 0) 
		{
			if (exp & 1) result *= base;
			base *= base;
			exp >>= 1;
		}
		return result;
	}
	template <typename T, typename U>
    auto pow(T base, U exp) noexcept
    {
        if constexpr (std::is_integral_v<T> && std::is_integral_v<U>) 
		{
			if (exp < 0) return 0;
			return pow_int(base, static_cast<unsigned int>(exp));
		}
        else 
		{
            return std::pow(base, exp);
        }
	}
	inline std::string& toggle_case(std::string& str, enums::letters_class to_letter_class) noexcept
	{
		if(to_letter_class == enums::letters_class::LOWER)
		{
			for(char& c : str) if(c >= 'A' && c <= 'Z') c += 32;
		}
		else if(to_letter_class == enums::letters_class::UPPER)
		{
			for(char& c : str) if(c >= 'a' && c <= 'z') c -= 32;
		}
		return str;
	}
	inline char get_keypress(bool re_show = false) 
	{
		#ifdef _WIN32
				char tmp = static_cast<char>(_getch());
				if(re_show) std::cout << tmp;
				return tmp;
		#else
				struct termios oldt, newt;
				if (tcgetattr(STDIN_FILENO, &oldt) != 0) return static_cast<char>(getchar());
				newt = oldt;
				newt.c_lflag &= ~(ICANON | ECHO);
				tcsetattr(STDIN_FILENO, TCSANOW, &newt);
				char ch = getchar();
				tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
				if(re_show) std::cout << ch;
				return ch;
		#endif
    }
    inline int choice(const std::vector<std::string>& opt, std::string message = "Enter Your Choice:") 
	{
        for (size_t i = 0; i < opt.size(); ++i) 
		{
            std::cout << "[" << i + 1 << "] " << opt[i] << '\n';
        }

        while(true) 
		{
            std::cout << message << "[ ]" << '\b';
            std::cout.flush();

            char c = get_keypress();
            std::cout << c << '\n';
            if (c >= '1' && c <= '9') 
			{
                int idx = c - '1';
                if (idx < static_cast<int>(opt.size())) 
				{
                    return idx;
                }
            }
            std::cout << "\a";
        }
	}
	inline char plain_choice(const std::string &choices)
	{
		std::cout << '[';
		for(std::size_t i = 0;i < choices.length();i++)
		{
			std::cout << choices[i] << ',';
		}
		std::cout << "\b]?";
		int ch = getchar();
		return (ch == EOF) ? '\0' : static_cast<char>(ch);
	}
	inline bool char_equ(char target_a, char target_b)
	{
		if(target_a == target_b) return true;
		else if(target_a + 32 == target_b) return true;
		else if(target_a == target_b + 32) return true;
		else return false;
	}
	inline enums::yesno yesorno(enums::yesno default_ = enums::yesno::Y, bool new_line = true)
	{
		if(default_ == enums::yesno::Y) std::cout << "[Y/n]?";
		else std::cout << "[y/N]?";
		char anwser = get_keypress(true);
		if(new_line) std::cout << std::endl;
		if(char_equ(anwser, 'Y')) return enums::yesno::Y;
		else if(char_equ(anwser, 'N')) return enums::yesno::N;
		else return default_;
	}
	
	inline bool isaterminal() noexcept
	{
		return (bool)CTOOLS_IS_TTY(stdout) != 0;
	}
	inline char turn_char(const int code) noexcept
	{
		return static_cast<char>(code);
	}
	inline int code_of(const char c) noexcept
	{
		return static_cast<int>(c);
	}
	inline void pause(const std::string &message = "Press any key to continue...")
	{
		std::cout << message;
		get_keypress();
	}
	inline std::string random_string(int length) 
	{
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> dis(0, sizeof(cconst::charset) - 2);

        std::string result;
        result.reserve(length);
        for (int i = 0; i < length; ++i) 
		{
            result += cconst::charset[dis(gen)];
        }
        return result;
    }
    inline std::string random_string(int length, const std::string& charset) 
	{
		if (charset.empty() || length <= 0) return {};
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, charset.size() - 1);

        std::string result;
        result.reserve(length);
        for (int i = 0; i < length; ++i) 
		{
            result += charset[dis(gen)];
        }
        return result;
    }
	inline void sleep(unsigned int ms)
	{
		#ifdef _WIN32
			Sleep(static_cast<DWORD>(ms));
		#else
			usleep(static_cast<useconds_t>(ms) * 1000);
		#endif
	}
	template <typename Type>
	class dynamic 
	{
	private:
		Type *ptr;
	public:
		template <typename... Args>
		dynamic(Args&&... args) 
		{
			ptr = new Type(std::forward<Args>(args)...);
		}
		~dynamic()
		{
			delete ptr;
		}
		dynamic(const dynamic&) = delete;
		dynamic& operator=(const dynamic&) = delete;
		dynamic(dynamic&& other) noexcept : ptr(other.ptr) 
		{
			other.ptr = nullptr;
		}
		dynamic& operator=(dynamic&& other) noexcept 
		{
			if (this != &other) 
			{
				delete ptr;
				ptr = other.ptr;
				other.ptr = nullptr;
			}
			return *this;
		}
		explicit operator Type() const 
		{
			if (ptr == nullptr) throw std::runtime_error("Accessing moved-from dynamic object");
			return *ptr;
		}
		explicit operator bool() const noexcept
		{
			return ptr != nullptr;
		}
		Type* get() const noexcept { return ptr; }
	};
	template <typename KeyType, typename ValueType>
	class key_value
	{
		private:
			KeyType *key;
			ValueType *value;
		public:
			key_value()
			{
				key = new KeyType;
				value = new ValueType;
			}
			key_value(const key_value&) = delete;
			key_value& operator=(const key_value&) = delete;
			void set_key(KeyType _key)
			{
				*key = _key;
			}
			void set_value(ValueType _value)
			{
				*value = _value;
			}
			~key_value()
			{
				delete key;
				delete value;
			}
	};
	/*
	template <typename KeyType, typename ValueType>
	class dictionary
	{
		private:
			KeyType *keyp = nullptr;
			ValueType *valuep = nullptr;
			std::size_t length = 0;
			std::size_t length_max = 0;
		public:
			dictionary(std::size_t init_size = 0)
			{
				keyp = new KeyType[init_size];
				valuep = new ValueType[init_size];
			}
			std::size_t get_length() {return length;}
			void add(KeyType key, ValueType value)
			{
				if(length + 1 > length_max)
				{
					length_max++;
					delete keyp[];
					delete valuep[];
					new 
				}
			}
	};
	*/
	template <typename T>
	T* create_object()
	{
		T *p = new T;
		return p;
	}
	template <typename T>
	T* initialized_object()
	{
		T *p = new T{};
		return p;
	}
	template <typename T>
	void del_ptr(T *p)
	{
		delete p;
	}
	template <typename T>
	void set_nullptr(T* &p)
	{
		p = nullptr;
	}
	template <typename T>
	void set_null_and_del(T* &p)
	{
		delete p;
		p = nullptr;
	}
	inline void cppio_optimise(bool undo_or_do = 1)
	{
		if(undo_or_do)
		{
			std::cin.tie(nullptr);
			std::ios::sync_with_stdio(false);
		}
		else
		{
			std::cin.tie(&std::cout);
			std::ios::sync_with_stdio(true);
		}
	}
	CTOOLS_NORETURN inline void fatal(const char *message, const int code = 1, const bool color = 0)
	{
		if(color) std::cerr << "\033[31m";
		if(message == nullptr)
		{
			std::cerr << "SEVERE LOGIC ERROR:\n\tIn function fatal(), parameter" 
				<< "message cannot a null pointer!";
			if(color) std::cerr << "\033[0m";
			std::cerr.flush();
			abort();
		}
		std::cerr << "fatal:\n\t" << message << "\nError code:"
			<< std::hex << std::showbase << code << std::dec << std::noshowbase
			<< '(' << code << ')';
		if(color) std::cerr << "\033[0m";
		std::cerr.flush();
		abort();
	}
	// Set all array's value
	template <typename Type>
	inline void setarray(Type* source, std::size_t size, Type target)
	{
		if(source == nullptr)
		{
			status::now = ctools::errors::INVALID_VALUE;
			return;
		}
		for(std::size_t i = 0; i < size; i++)
		{
			source[i] = target;
		}
	}
	inline bool enable_ansi_support() 
	{
		#ifdef _WIN32
			HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
			if (hOut == INVALID_HANDLE_VALUE) return false;
			DWORD dwMode = 0;
			if (!GetConsoleMode(hOut, &dwMode)) return false;
			dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
			if (!SetConsoleMode(hOut, dwMode)) return false;
		#endif
			return true;
	}
	template <typename Type>
	class auto_ptr
	{
		private:
			Type* data;
		public:
			explicit auto_ptr(Type* init = nullptr) noexcept : data(init) {}
			~auto_ptr() 
			{
				delete data;
			}
			auto_ptr(const auto_ptr&) = delete;
			auto_ptr& operator=(const auto_ptr&) = delete;
			auto_ptr(auto_ptr&& other) noexcept : data(other.data)
			{
				other.data = nullptr;
			}
			auto_ptr& operator=(auto_ptr&& other) noexcept 
			{
				if (this != &other) {
					delete data;
					data = other.data;
					other.data = nullptr;
				}
				return *this;
			}
			Type& operator*() { return *data; }
			const Type& operator*() const { return *data; }
			Type* operator->() { return data; }
			const Type* operator->() const { return data; }
			Type* get() const noexcept { return data; }
			Type* release() noexcept 
			{
				Type* tmp = data;
				data = nullptr;
				return tmp;
			}
			void reset(Type* p = nullptr) noexcept 
			{
				if (data != p) 
				{
					delete data;
					data = p;
				}
			}
			explicit operator bool() const noexcept { return data != nullptr; }
	};
	template <typename F>
	class scope_exit
	{
		private:
			F f_;
			bool active_ = true;
		public:
			explicit scope_exit(F f) noexcept(std::is_nothrow_move_constructible_v<F>)
				: f_(std::move(f)) {}

			scope_exit(scope_exit&& other) noexcept(std::is_nothrow_move_constructible_v<F>)
				: f_(std::move(other.f_)), active_(other.active_)
			{
				other.active_ = false;
			}
			scope_exit(const scope_exit&) = delete;
			scope_exit& operator=(const scope_exit&) = delete;
			scope_exit& operator=(scope_exit&&) = delete;
			~scope_exit() noexcept { if (active_) f_(); }
			void dismiss() noexcept { active_ = false; }
	};
	template <typename F>
	scope_exit(F) -> scope_exit<std::decay_t<F>>;

	// Recommendation
	template <typename F>
	scope_exit<std::decay_t<F>> make_scope_exit(F&& f)
		noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>)
	{
		return scope_exit<std::decay_t<F>>(std::forward<F>(f));
	}
	// WARNING! Please start a new line before you call it if you dose't want clear screen.
	inline void small_progress_bar(const short now_progress, const bool completed = false)
	{
		if(now_progress > 5)
		{
			status::now = errors::INVALID_VALUE;
			return;
		}
		if(completed)
		{
			std::cout << "\rDone. ";
		}
		std::cout << '\r';
		switch(now_progress)
		{
			case 1:
				std::cout << cconst::LOAD_PROGRESS_CHAR[0] << std::flush;
				break;
			case 2:
				std::cout << cconst::LOAD_PROGRESS_CHAR[1] << std::flush;
				break;
			case 3:
				std::cout << cconst::LOAD_PROGRESS_CHAR[2] << std::flush;
				break;
			case 4:
				std::cout << cconst::LOAD_PROGRESS_CHAR[3] << std::flush;
				break;
			case 5:
				std::cout << cconst::LOAD_PROGRESS_CHAR[4] << std::flush;
				break;
			default:
				status::now = errors::ACCIDENTAL_DATA;
		}
	}
	inline std::size_t strlen(const char a[])
	{
		if(a == nullptr) return 0;
		std::size_t i = 0;
		while(a[i] != '\0') i++;
		return i;
	}
	template <typename... Args>
	class advanced_event_system 
	{
		private:
			std::unordered_map<std::string, std::vector<std::function<void(Args...)>>> triggers;
		public:
			void on(const std::string& trigger_name, std::function<void(Args...)> action)
			{
				triggers[trigger_name].push_back(action);
			}

			void emit(const std::string& name, const Args&... args) 
			{
				auto it = triggers.find(name);
				if (it == triggers.end()) return;
				for (auto& act : it->second) act(args...);
			}
	};
	inline std::string omit_space(std::string &target) 
	{
		std::string temp;
		temp.reserve(target.length());
		for(char c : target)
		{
			if(c != ' ') temp += c;
		}
		return temp;
	}
	inline void beep(unsigned int frequency = 800, unsigned int duration_ms = 200) 
	{
		#ifdef _WIN32
			if (frequency >= 37 && frequency <= 32767 && duration_ms > 0) Beep(frequency, duration_ms);
		#else
			(void)frequency;
			(void)duration_ms;
			if (duration_ms > 0)
			{
				std::putchar('\a');
				std::fflush(stdout);
			}
		#endif
	}
	#ifdef _WIN32
		inline bool in_windows_terminal() 
		{
			#if defined(_MSC_VER)
				char* wt_session = nullptr;
				size_t sz = 0;
				if (_dupenv_s(&wt_session, &sz, "WT_SESSION") == 0 && wt_session != nullptr) 
				{
					bool result = wt_session[0] != '\0';
					free(wt_session);
					return result;
				}
				return false;
			#else
				const char* wt_session = std::getenv("WT_SESSION");
				return wt_session != nullptr && wt_session[0] != '\0';
			#endif
		}
	#else
		inline bool in_windows_terminal()
		{
			return 0;
		}
	#endif
	inline void exit_time(){}
	template <typename TargetType, typename SourceType>
	TargetType type_cast(SourceType&& from)
	{
		return static_cast<TargetType>(std::forward<SourceType>(from));
	}
	inline std::ostream* cppio_tied() noexcept
	{
		return std::cin.tie();
	}
	inline long cpp_version() noexcept
	{
		return COMPILE_STD;
	}
	inline const char* version_string() noexcept
	{
		return CTOOLS_VERSION_STRING;
	}
	// Placeholder mode
	inline constexpr void noop() noexcept {}
	// Parameter-swallowing mode
	template <typename... Args>
	inline constexpr void noop(Args&&...) noexcept {}
}
//Ctrl
namespace ctrl
{
	// Standard ASCII ctrl char 0x00~0x1F + 0x7F, 0x1B
    inline constexpr char NUL = '\x00';
    inline constexpr char SOH = '\x01';
    inline constexpr char STX = '\x02';
    inline constexpr char ETX = '\x03';
    inline constexpr char EOT = '\x04';
    inline constexpr char ENQ = '\x05';
    inline constexpr char ACK = '\x06';
    inline constexpr char BEL = '\a';
    inline constexpr char BS  = '\b'; 
    inline constexpr char TAB = '\t';
    inline constexpr char LF  = '\n';
    inline constexpr char VT  = '\v';
    inline constexpr char FF  = '\f';
    inline constexpr char CR  = '\r';
    inline constexpr char SO  = '\x0E';
    inline constexpr char SI  = '\x0F';
    inline constexpr char DEL = '\x7F';
	inline constexpr char COLOR_CTRL = '\x1B';
	// WARNING! Windows CMD can't use ASCII \x1b char! Pleace use system("color ..."); 
	inline std::string set_color(int code) 
	{
		#ifdef _WIN32
			if(ctools::in_windows_terminal()) return std::string(1, COLOR_CTRL) + "[" + std::to_string(code) + "m";
			else
			{
				ctools::status::now = ctools::errors::ENV_UNAPPLICABLE;
			}
			return "";
		#else
			return std::string(1, COLOR_CTRL) + "[" + std::to_string(code) + "m";
		#endif

	}
	inline const std::string RED = set_color(31);
    inline const std::string GREEN = set_color(32);
    inline const std::string YELLOW = set_color(33);
    inline const std::string RESET = set_color(0);
	inline const std::string WIN_LF = "\r\n";
	#ifdef _WIN32
		inline const std::string PLATFORM_LF = "\r\n";
		inline const char console_file[] = "CON";
		inline const char null_device[] = "NUL";
	#else
		inline const std::string PLATFORM_LF = "\n";
		inline const char console_file[] = "/dev/stdout";
		inline const char null_device[] = "/dev/null";
	#endif
}
//end

// Indicate ctools is ready.
#define CTOOLS_READY 1

#pragma message("[OK] ctools load completed.")

#endif // CMEI_CTOOLS_HPP
