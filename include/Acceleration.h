#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Acceleration : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::acceleration_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			ACCELERATION_ENUM source_unit,
			ACCELERATION_ENUM target_unit)
		{
			const double src_mps2 = Acceleration_To_Mps2(source_unit);
			const double dst_mps2 = Acceleration_To_Mps2(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_mps2) / dst_mps2);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Acceleration_To_Mps2(ACCELERATION_ENUM unit)
		{
			switch (unit)
			{
			case ACCELERATION_ENUM::METERS_PER_SECOND_SQUARED:     return 1.0;
			case ACCELERATION_ENUM::CENTIMETERS_PER_SECOND_SQUARED: return 0.01;
			case ACCELERATION_ENUM::STANDARD_GRAVITY:               return 9.80665;
			case ACCELERATION_ENUM::FEET_PER_SECOND_SQUARED:        return 0.3048;
			case ACCELERATION_ENUM::INCHES_PER_SECOND_SQUARED:      return 0.0254;
			default:
				throw std::invalid_argument("Invalid acceleration unit.");
			}
		}

		static constexpr const char* Unit_Symbol(ACCELERATION_ENUM unit)
		{
			switch (unit)
			{
			case ACCELERATION_ENUM::METERS_PER_SECOND_SQUARED:     return "m/s^2";
			case ACCELERATION_ENUM::CENTIMETERS_PER_SECOND_SQUARED: return "cm/s^2";
			case ACCELERATION_ENUM::STANDARD_GRAVITY:               return "g";
			case ACCELERATION_ENUM::FEET_PER_SECOND_SQUARED:        return "ft/s^2";
			case ACCELERATION_ENUM::INCHES_PER_SECOND_SQUARED:      return "in/s^2";
			default:
				throw std::invalid_argument("Invalid acceleration unit.");
			}
		}
	};
}