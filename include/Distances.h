#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Distances : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::distance_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			DISTANCE_ENUM source_unit,
			DISTANCE_ENUM target_unit)
		{
			const double src_m = Distance_To_Meters(source_unit);
			const double dst_m = Distance_To_Meters(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_m) / dst_m);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		// Preserves legacy parameter ordering (source_unit, value, target_unit)
		static constexpr Results<T> Convert(
			DISTANCE_ENUM source_unit,
			T value,
			DISTANCE_ENUM target_unit)
		{
			return Convert(value, source_unit, target_unit);
		}

	private:
		static constexpr double INCH_IN_M = 0.0254;
		static constexpr double FOOT_IN_M = 0.3048;
		static constexpr double MILE_IN_M = 1609.344;

		static constexpr double Distance_To_Meters(DISTANCE_ENUM unit)
		{
			switch (unit)
			{
			case DISTANCE_ENUM::CENTIMETERS: return 0.01;
			case DISTANCE_ENUM::METERS:      return 1.0;
			case DISTANCE_ENUM::KILOMETERS:  return 1000.0;
			case DISTANCE_ENUM::INCHES:      return INCH_IN_M;
			case DISTANCE_ENUM::FEET:        return FOOT_IN_M;
			case DISTANCE_ENUM::MILES:       return MILE_IN_M;
			default:
				throw std::invalid_argument("Invalid distance unit.");
			}
		}

		static constexpr const char* Unit_Symbol(DISTANCE_ENUM unit)
		{
			switch (unit)
			{
			case DISTANCE_ENUM::CENTIMETERS: return "cm";
			case DISTANCE_ENUM::METERS:      return "m";
			case DISTANCE_ENUM::KILOMETERS:  return "km";
			case DISTANCE_ENUM::INCHES:      return "in";
			case DISTANCE_ENUM::FEET:        return "ft";
			case DISTANCE_ENUM::MILES:       return "mi";
			default:
				throw std::invalid_argument("Invalid distance unit.");
			}
		}
	};
}