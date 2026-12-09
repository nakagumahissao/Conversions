#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Areas : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::area_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			AREA_ENUM source_unit,
			AREA_ENUM target_unit)
		{
			const double src_m2 = Area_To_Square_Meters(source_unit);
			const double dst_m2 = Area_To_Square_Meters(target_unit);

			const double square_meters = static_cast<double>(value) * src_m2;
			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: (square_meters / dst_m2);

			Results<T> results{};
			results.set_result(
				Area_Symbol(source_unit),
				value,
				Area_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Area_To_Square_Meters(AREA_ENUM unit)
		{
			switch (unit)
			{
			case AREA_ENUM::SQUARE_CENTIMETERS: return 0.0001;
			case AREA_ENUM::SQUARE_METERS:      return 1.0;
			case AREA_ENUM::SQUARE_KILOMETERS:  return 1000000.0;
			case AREA_ENUM::SQUARE_INCHES:      return 0.00064516;
			case AREA_ENUM::SQUARE_FEET:        return 0.09290304;
			case AREA_ENUM::HECTARES:           return 10000.0;
			case AREA_ENUM::ACRES:              return 4046.8564224;
			default:
				throw std::invalid_argument("Invalid area unit.");
			}
		}

		static constexpr const char* Area_Symbol(AREA_ENUM unit)
		{
			switch (unit)
			{
			case AREA_ENUM::SQUARE_CENTIMETERS: return "cm^2";
			case AREA_ENUM::SQUARE_METERS:      return "m^2";
			case AREA_ENUM::SQUARE_KILOMETERS:  return "km^2";
			case AREA_ENUM::SQUARE_INCHES:      return "in^2";
			case AREA_ENUM::SQUARE_FEET:        return "ft^2";
			case AREA_ENUM::HECTARES:           return "ha";
			case AREA_ENUM::ACRES:              return "ac";
			default:
				throw std::invalid_argument("Invalid area unit.");
			}
		}
	};
}