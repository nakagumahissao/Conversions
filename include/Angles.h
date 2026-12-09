#pragma once

#include <numbers>
#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Angles : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::angle_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			ANGLE_ENUM source_unit,
			ANGLE_ENUM target_unit)
		{
			const double src_rad = Angle_To_Radians(source_unit);
			const double dst_rad = Angle_To_Radians(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_rad) / dst_rad);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double TWO_PI = 2.0 * std::numbers::pi;

		static constexpr double Angle_To_Radians(ANGLE_ENUM unit)
		{
			switch (unit)
			{
			case ANGLE_ENUM::RADIANS:     return 1.0;
			case ANGLE_ENUM::DEGREES:     return std::numbers::pi / 180.0;
			case ANGLE_ENUM::GRADIANS:    return std::numbers::pi / 200.0;
			case ANGLE_ENUM::ARCMINUTES:  return std::numbers::pi / (180.0 * 60.0);
			case ANGLE_ENUM::ARCSECONDS:  return std::numbers::pi / (180.0 * 3600.0);
			case ANGLE_ENUM::REVOLUTIONS: return TWO_PI;
			default:
				throw std::invalid_argument("Invalid angle unit.");
			}
		}

		static constexpr const char* Unit_Symbol(ANGLE_ENUM unit)
		{
			switch (unit)
			{
			case ANGLE_ENUM::RADIANS:     return "rad";
			case ANGLE_ENUM::DEGREES:     return "deg";
			case ANGLE_ENUM::GRADIANS:    return "grad";
			case ANGLE_ENUM::ARCMINUTES:  return "arcmin";
			case ANGLE_ENUM::ARCSECONDS:  return "arcsec";
			case ANGLE_ENUM::REVOLUTIONS: return "rev";
			default:
				throw std::invalid_argument("Invalid angle unit.");
			}
		}
	};
}