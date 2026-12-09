#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Temperatures : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		// Converts value from source_unit to target_unit and returns Results<T>
		static constexpr Results<T> Convert(T value, TEMP_UNIT_ENUM source_unit, TEMP_UNIT_ENUM target_unit)
		{
			const double celsius = To_Celsius(source_unit, static_cast<double>(value));
			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: From_Celsius(target_unit, celsius);

			Results<T> results{};
			results.set_result(
				Temp_Symbol(source_unit),
				value,
				Temp_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double To_Celsius(TEMP_UNIT_ENUM unit, double value)
		{
			switch (unit)
			{
			case TEMP_UNIT_ENUM::CELSIUS:    return value;
			case TEMP_UNIT_ENUM::FAHRENHEIT: return (value - 32.0) * 5.0 / 9.0;
			case TEMP_UNIT_ENUM::KELVIN:     return value - 273.15;
			default:
				throw std::invalid_argument("Invalid source temperature unit.");
			}
		}

		static constexpr double From_Celsius(TEMP_UNIT_ENUM unit, double celsius)
		{
			switch (unit)
			{
			case TEMP_UNIT_ENUM::CELSIUS:    return celsius;
			case TEMP_UNIT_ENUM::FAHRENHEIT: return (celsius * 9.0 / 5.0) + 32.0;
			case TEMP_UNIT_ENUM::KELVIN:     return celsius + 273.15;
			default:
				throw std::invalid_argument("Invalid target temperature unit.");
			}
		}

		static constexpr const char* Temp_Symbol(TEMP_UNIT_ENUM unit)
		{
			switch (unit)
			{
			case TEMP_UNIT_ENUM::FAHRENHEIT: return "F";
			case TEMP_UNIT_ENUM::CELSIUS:    return "C";
			case TEMP_UNIT_ENUM::KELVIN:     return "K";
			default:
				throw std::invalid_argument("Invalid temperature unit.");
			}
		}
	};

	template <typename T>
	using temperatures = Temperatures<T>;
}