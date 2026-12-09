#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Power : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, POWER_ENUM source_unit, POWER_ENUM target_unit)
		{
			const double src_w = Power_To_Watts(source_unit);
			const double dst_w = Power_To_Watts(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_w) / dst_w);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double BTU_PER_HOUR_IN_WATTS = 1055.05585262 / 3600.0; // International Table BTU/h to W

		static constexpr double Power_To_Watts(POWER_ENUM unit)
		{
			switch (unit)
			{
			case POWER_ENUM::MICROWATTS:             return 1e-6;
			case POWER_ENUM::MILLIWATTS:             return 1e-3;
			case POWER_ENUM::WATTS:                  return 1.0;
			case POWER_ENUM::KILOWATTS:              return 1000.0;
			case POWER_ENUM::MEGAWATTS:              return 1e6;
			case POWER_ENUM::GIGAWATTS:              return 1e9;
			case POWER_ENUM::HORSEPOWER_MECHANICAL:  return 745.69987158227022; // 550 ft*lbf/s
			case POWER_ENUM::HORSEPOWER_METRIC:      return 735.49875;        // 75 kgf*m/s
			case POWER_ENUM::BTU_PER_HOUR:           return BTU_PER_HOUR_IN_WATTS;
			default:
				throw std::invalid_argument("Invalid power unit.");
			}
		}

		static constexpr const char* Unit_Symbol(POWER_ENUM unit)
		{
			switch (unit)
			{
			case POWER_ENUM::MICROWATTS:             return "uW";
			case POWER_ENUM::MILLIWATTS:             return "mW";
			case POWER_ENUM::WATTS:                  return "W";
			case POWER_ENUM::KILOWATTS:              return "kW";
			case POWER_ENUM::MEGAWATTS:              return "MW";
			case POWER_ENUM::GIGAWATTS:              return "GW";
			case POWER_ENUM::HORSEPOWER_MECHANICAL:  return "hp (I)";
			case POWER_ENUM::HORSEPOWER_METRIC:      return "hp (M)";
			case POWER_ENUM::BTU_PER_HOUR:           return "BTU/h";
			default:
				throw std::invalid_argument("Invalid power unit.");
			}
		}
	};

	template <typename T>
	using power = Power<T>;
}