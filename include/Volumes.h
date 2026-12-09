#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Volumes : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, VOLUME_ENUM source_unit, VOLUME_ENUM target_unit)
		{
			const double src_m3 = Volume_To_Cubic_Meters(source_unit);
			const double dst_m3 = Volume_To_Cubic_Meters(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_m3) / dst_m3);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double INCH_IN_M = 0.0254;
		static constexpr double FOOT_IN_M = 0.3048;
		static constexpr double CUBIC_INCH_IN_M3 = INCH_IN_M * INCH_IN_M * INCH_IN_M;
		static constexpr double CUBIC_FOOT_IN_M3 = FOOT_IN_M * FOOT_IN_M * FOOT_IN_M;
		static constexpr double US_GALLON_IN_M3 = 231.0 * CUBIC_INCH_IN_M3; // exact US liquid gallon (231 in^3)

		static constexpr double Volume_To_Cubic_Meters(VOLUME_ENUM unit)
		{
			switch (unit)
			{
			case VOLUME_ENUM::CUBIC_MILLIMETERS: return 1e-9;
			case VOLUME_ENUM::CUBIC_CENTIMETERS: return 1e-6;
			case VOLUME_ENUM::CUBIC_METERS:      return 1.0;
			case VOLUME_ENUM::CUBIC_INCHES:      return CUBIC_INCH_IN_M3;
			case VOLUME_ENUM::CUBIC_FEET:        return CUBIC_FOOT_IN_M3;
			case VOLUME_ENUM::MILLILITERS:       return 1e-6;
			case VOLUME_ENUM::DECILITERS:        return 1e-4;
			case VOLUME_ENUM::LITERS:            return 1e-3;
			case VOLUME_ENUM::TEASPOONS:         return US_GALLON_IN_M3 / 768.0; // US teaspoon (1/6 fl oz)
			case VOLUME_ENUM::TABLESPOONS:       return US_GALLON_IN_M3 / 256.0; // US tablespoon (1/2 fl oz)
			case VOLUME_ENUM::FLUID_OUNCES:      return US_GALLON_IN_M3 / 128.0; // US fluid ounce (1/128 US gal)
			case VOLUME_ENUM::CUPS:              return US_GALLON_IN_M3 / 16.0;  // US legal/customary cup (1/16 US gal)
			case VOLUME_ENUM::PINTS:             return US_GALLON_IN_M3 / 8.0;   // US liquid pint (1/8 US gal)
			case VOLUME_ENUM::QUARTS:            return US_GALLON_IN_M3 / 4.0;   // US liquid quart (1/4 US gal)
			case VOLUME_ENUM::GALLONS:           return US_GALLON_IN_M3;         // US liquid gallon
			default:
				throw std::invalid_argument("Invalid volume unit.");
			}
		}

		static constexpr const char* Unit_Symbol(VOLUME_ENUM unit)
		{
			switch (unit)
			{
			case VOLUME_ENUM::CUBIC_MILLIMETERS: return "mm^3";
			case VOLUME_ENUM::CUBIC_CENTIMETERS: return "cm^3";
			case VOLUME_ENUM::CUBIC_METERS:      return "m^3";
			case VOLUME_ENUM::CUBIC_INCHES:      return "in^3";
			case VOLUME_ENUM::CUBIC_FEET:        return "ft^3";
			case VOLUME_ENUM::MILLILITERS:       return "mL";
			case VOLUME_ENUM::DECILITERS:        return "dL";
			case VOLUME_ENUM::LITERS:            return "L";
			case VOLUME_ENUM::TEASPOONS:         return "tsp";
			case VOLUME_ENUM::TABLESPOONS:       return "tbsp";
			case VOLUME_ENUM::FLUID_OUNCES:      return "fl oz";
			case VOLUME_ENUM::CUPS:              return "cup";
			case VOLUME_ENUM::PINTS:             return "pt";
			case VOLUME_ENUM::QUARTS:            return "qt";
			case VOLUME_ENUM::GALLONS:           return "gal";
			default:
				throw std::invalid_argument("Invalid volume unit.");
			}
		}
	};

	template <typename T>
	using volumes = Volumes<T>;
}