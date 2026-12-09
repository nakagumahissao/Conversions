#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Densities : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::density_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			DENSITY_ENUM source_unit,
			DENSITY_ENUM target_unit)
		{
			const double src_kgm3 = Density_To_Kgm3(source_unit);
			const double dst_kgm3 = Density_To_Kgm3(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_kgm3) / dst_kgm3);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double LB_IN_KG = 0.45359237;
		static constexpr double IN3_IN_M3 = 0.0254 * 0.0254 * 0.0254;
		static constexpr double FT3_IN_M3 = 1728.0 * IN3_IN_M3;
		static constexpr double US_GAL_IN_M3 = 231.0 * IN3_IN_M3;

		static constexpr double Density_To_Kgm3(DENSITY_ENUM unit)
		{
			switch (unit)
			{
			case DENSITY_ENUM::KILOGRAMS_PER_CUBIC_METER:      return 1.0;
			case DENSITY_ENUM::GRAMS_PER_CUBIC_CENTIMETER: return 1000.0;
			case DENSITY_ENUM::GRAMS_PER_LITER:              return 1.0;
			case DENSITY_ENUM::POUNDS_PER_CUBIC_FOOT:        return LB_IN_KG / FT3_IN_M3;
			case DENSITY_ENUM::POUNDS_PER_CUBIC_INCH:        return LB_IN_KG / IN3_IN_M3;
			case DENSITY_ENUM::POUNDS_PER_US_GALLON:         return LB_IN_KG / US_GAL_IN_M3;
			default:
				throw std::invalid_argument("Invalid density unit.");
			}
		}

		static constexpr const char* Unit_Symbol(DENSITY_ENUM unit)
		{
			switch (unit)
			{
			case DENSITY_ENUM::KILOGRAMS_PER_CUBIC_METER:      return "kg/m^3";
			case DENSITY_ENUM::GRAMS_PER_CUBIC_CENTIMETER: return "g/cm^3";
			case DENSITY_ENUM::GRAMS_PER_LITER:              return "g/L";
			case DENSITY_ENUM::POUNDS_PER_CUBIC_FOOT:        return "lb/ft^3";
			case DENSITY_ENUM::POUNDS_PER_CUBIC_INCH:        return "lb/in^3";
			case DENSITY_ENUM::POUNDS_PER_US_GALLON:         return "lb/gal";
			default:
				throw std::invalid_argument("Invalid density unit.");
			}
		}
	};
}
