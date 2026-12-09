#pragma once

#if defined(_WIN32)
#if defined(NAKALIB_EXPORTS)
#define NAKALIB_API __declspec(dllexport)
#else
#define NAKALIB_API __declspec(dllimport)
#endif
#else
#define NAKALIB_API
#endif

#include <iostream>
#include <sstream>
#include <string>

namespace nakaguma::math::conversions
{
	template <typename T>
	class Results
	{
	private:
		std::string source_unit{};
		T source_value{};

		std::string target_unit{};
		T result_value{};

	public:
		Results() = default;

		Results(const std::string& source_unit, T source_value, const std::string& target_unit, T result_value)
			: source_unit(source_unit), source_value(source_value), target_unit(target_unit), result_value(result_value) {}

		~Results() = default;

		std::string get_source_unit()
		{
			return this->source_unit;
		}

		std::string get_target_unit()
		{
			return this->target_unit;
		}

		T get_source_value()
		{
			return this->source_value;
		}

		T get_result_value()
		{
			return this->result_value;
		}

		std::string get_result() const
		{
			std::ostringstream oss;
			oss << source_value << " " << source_unit << " => " << result_value << " " << target_unit;
			return oss.str();
		}

		void set_result(const std::string& src_unit, T src_value, const std::string& tgt_unit, T rst_value)
		{
			source_unit = src_unit;
			source_value = src_value;
			target_unit = tgt_unit;
			result_value = rst_value;
		}

		friend std::ostream& operator<<(std::ostream& os, const Results<T>& res)
		{
			return os << res.get_result();
		}
	};
}