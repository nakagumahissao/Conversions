#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Time_Conversions : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(
			T value,
			TIME_CONVERSIONS_ENUM source_unit,
			TIME_CONVERSIONS_ENUM target_unit)
		{
			const double src_s = Time_To_Seconds(source_unit);
			const double dst_s = Time_To_Seconds(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_s) / dst_s);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Time_To_Seconds(TIME_CONVERSIONS_ENUM unit)
		{
			switch (unit)
			{
			case TIME_CONVERSIONS_ENUM::NANOSECONDS:  return 1e-9;
			case TIME_CONVERSIONS_ENUM::MICROSECONDS: return 1e-6;
			case TIME_CONVERSIONS_ENUM::MILLISECONDS: return 1e-3;
			case TIME_CONVERSIONS_ENUM::SECONDS:      return 1.0;
			case TIME_CONVERSIONS_ENUM::MINUTES:      return 60.0;
			case TIME_CONVERSIONS_ENUM::HOURS:        return 3600.0;
			case TIME_CONVERSIONS_ENUM::DAYS:         return 86400.0;
			case TIME_CONVERSIONS_ENUM::WEEKS:        return 604800.0;
			case TIME_CONVERSIONS_ENUM::YEARS_JULIAN: return 31557600.0; // 365.25 days
			default:
				throw std::invalid_argument("Invalid time unit.");
			}
		}

		static constexpr const char* Unit_Symbol(TIME_CONVERSIONS_ENUM unit)
		{
			switch (unit)
			{
			case TIME_CONVERSIONS_ENUM::NANOSECONDS:  return "ns";
			case TIME_CONVERSIONS_ENUM::MICROSECONDS: return "us";
			case TIME_CONVERSIONS_ENUM::MILLISECONDS: return "ms";
			case TIME_CONVERSIONS_ENUM::SECONDS:      return "s";
			case TIME_CONVERSIONS_ENUM::MINUTES:      return "min";
			case TIME_CONVERSIONS_ENUM::HOURS:        return "h";
			case TIME_CONVERSIONS_ENUM::DAYS:         return "d";
			case TIME_CONVERSIONS_ENUM::WEEKS:        return "wk";
			case TIME_CONVERSIONS_ENUM::YEARS_JULIAN: return "yr";
			default:
				throw std::invalid_argument("Invalid time unit.");
			}
		}
	};

	template <typename T>
	using time_conversions = Time_Conversions<T>;
}