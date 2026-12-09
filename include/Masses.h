#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Masses : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, MASS_ENUM source_unit, MASS_ENUM target_unit)
		{
			const double src_kg = Mass_To_Kilograms(source_unit);
			const double dst_kg = Mass_To_Kilograms(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_kg) / dst_kg);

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
		static constexpr double STANDARD_GRAVITY = 9.80665;
		static constexpr double FOOT_IN_M = 0.3048;

		static constexpr double Mass_To_Kilograms(MASS_ENUM unit)
		{
			switch (unit)
			{
			case MASS_ENUM::MICROGRAMS:         return 1e-9;
			case MASS_ENUM::MILLIGRAMS:         return 1e-6;
			case MASS_ENUM::GRAMS:              return 1e-3;
			case MASS_ENUM::KILOGRAMS:          return 1.0;
			case MASS_ENUM::METRIC_TONS:        return 1000.0;
			case MASS_ENUM::OUNCES:             return LB_IN_KG / 16.0;
			case MASS_ENUM::POUNDS:             return LB_IN_KG;
			case MASS_ENUM::STONES:             return 14.0 * LB_IN_KG;
			case MASS_ENUM::US_SHORT_TONS:      return 2000.0 * LB_IN_KG;
			case MASS_ENUM::IMPERIAL_LONG_TONS: return 2240.0 * LB_IN_KG;
			case MASS_ENUM::SLUGS:              return LB_IN_KG * STANDARD_GRAVITY / FOOT_IN_M;
			default:
				throw std::invalid_argument("Invalid mass unit.");
			}
		}

		static constexpr const char* Unit_Symbol(MASS_ENUM unit)
		{
			switch (unit)
			{
			case MASS_ENUM::MICROGRAMS:         return "ug";
			case MASS_ENUM::MILLIGRAMS:         return "mg";
			case MASS_ENUM::GRAMS:              return "g";
			case MASS_ENUM::KILOGRAMS:          return "kg";
			case MASS_ENUM::METRIC_TONS:        return "t";
			case MASS_ENUM::OUNCES:             return "oz";
			case MASS_ENUM::POUNDS:             return "lb";
			case MASS_ENUM::STONES:             return "st";
			case MASS_ENUM::US_SHORT_TONS:      return "short ton";
			case MASS_ENUM::IMPERIAL_LONG_TONS: return "long ton";
			case MASS_ENUM::SLUGS:              return "slug";
			default:
				throw std::invalid_argument("Invalid mass unit.");
			}
		}
	};

	template <typename T>
	using masses = Masses<T>;
}