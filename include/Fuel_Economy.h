#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Fuel_Economy : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		// Canonical internal representation: kilometers per liter (km/L)
		static constexpr Results<T> Convert(T value, FUEL_ECONOMY_ENUM source_unit, FUEL_ECONOMY_ENUM target_unit)
		{
			const double v = static_cast<double>(value);
			const double km_per_l = To_Km_Per_Liter(v, source_unit);
			const double converted = (source_unit == target_unit)
				? v
				: From_Km_Per_Liter(km_per_l, target_unit);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double KM_PER_MILE = 1.609344;
		static constexpr double LITERS_PER_US_GAL = 231.0 * 0.0254 * 0.0254 * 0.0254 * 1000.0;
		static constexpr double LITERS_PER_IMP_GAL = 4.54609;

		static constexpr double To_Km_Per_Liter(double val, FUEL_ECONOMY_ENUM unit)
		{
			switch (unit)
			{
			case FUEL_ECONOMY_ENUM::KILOMETERS_PER_LITER:
				return val;
			case FUEL_ECONOMY_ENUM::MILES_PER_US_GALLON:
				return (val * KM_PER_MILE) / LITERS_PER_US_GAL;
			case FUEL_ECONOMY_ENUM::MILES_PER_IMPERIAL_GALLON:
				return (val * KM_PER_MILE) / LITERS_PER_IMP_GAL;
			case FUEL_ECONOMY_ENUM::LITERS_PER_100_KILOMETERS:
				if (val == 0.0)
				{
					throw std::invalid_argument("Fuel consumption in L/100km cannot be zero.");
				}
				return 100.0 / val;
			default:
				throw std::invalid_argument("Invalid fuel economy unit.");
			}
		}

		static constexpr double From_Km_Per_Liter(double km_per_l, FUEL_ECONOMY_ENUM unit)
		{
			switch (unit)
			{
			case FUEL_ECONOMY_ENUM::KILOMETERS_PER_LITER:
				return km_per_l;
			case FUEL_ECONOMY_ENUM::MILES_PER_US_GALLON:
				return (km_per_l * LITERS_PER_US_GAL) / KM_PER_MILE;
			case FUEL_ECONOMY_ENUM::MILES_PER_IMPERIAL_GALLON:
				return (km_per_l * LITERS_PER_IMP_GAL) / KM_PER_MILE;
			case FUEL_ECONOMY_ENUM::LITERS_PER_100_KILOMETERS:
				if (km_per_l == 0.0)
				{
					throw std::invalid_argument("Fuel economy cannot be zero when converting to L/100km.");
				}
				return 100.0 / km_per_l;
			default:
				throw std::invalid_argument("Invalid fuel economy unit.");
			}
		}

		static constexpr const char* Unit_Symbol(FUEL_ECONOMY_ENUM unit)
		{
			switch (unit)
			{
			case FUEL_ECONOMY_ENUM::KILOMETERS_PER_LITER:      return "km/L";
			case FUEL_ECONOMY_ENUM::MILES_PER_US_GALLON:       return "MPG (US)";
			case FUEL_ECONOMY_ENUM::MILES_PER_IMPERIAL_GALLON: return "MPG (Imp)";
			case FUEL_ECONOMY_ENUM::LITERS_PER_100_KILOMETERS: return "L/100km";
			default:
				throw std::invalid_argument("Invalid fuel economy unit.");
			}
		}
	};

	template <typename T>
	using fueleconomy = Fuel_Economy<T>;
}