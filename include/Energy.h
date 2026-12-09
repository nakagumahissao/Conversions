#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Energy : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::energy_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(T value, ENERGY_ENUM source_unit, ENERGY_ENUM target_unit)
		{
			const double src_j = Energy_To_Joules(source_unit);
			const double dst_j = Energy_To_Joules(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_j) / dst_j);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double CAL_TH_IN_J = 4.184;
		static constexpr double BTU_IT_IN_J = 1055.05585262;
		static constexpr double EV_IN_J = 1.602176634e-19;
		static constexpr double FTLBF_IN_J = 0.45359237 * 9.80665 * 0.3048;

		static constexpr double Energy_To_Joules(ENERGY_ENUM unit)
		{
			switch (unit)
			{
			case ENERGY_ENUM::JOULES:                  return 1.0;
			case ENERGY_ENUM::KILOJOULES:              return 1000.0;
			case ENERGY_ENUM::MEGAJOULES:              return 1000000.0;
			case ENERGY_ENUM::GIGAJOULES:              return 1000000000.0;
			case ENERGY_ENUM::WATT_HOURS:              return 3600.0;
			case ENERGY_ENUM::KILOWATT_HOURS:          return 3600000.0;
			case ENERGY_ENUM::CALORIES_THERMOCHEMICAL: return CAL_TH_IN_J;
			case ENERGY_ENUM::KILOCALORIES:            return CAL_TH_IN_J * 1000.0;
			case ENERGY_ENUM::BTU_IT:                  return BTU_IT_IN_J;
			case ENERGY_ENUM::ELECTRONVOLTS:           return EV_IN_J;
			case ENERGY_ENUM::FOOT_POUNDS_FORCE:      return FTLBF_IN_J;
			default:
				throw std::invalid_argument("Invalid energy unit.");
			}
		}

		static constexpr const char* Unit_Symbol(ENERGY_ENUM unit)
		{
			switch (unit)
			{
			case ENERGY_ENUM::JOULES:                  return "J";
			case ENERGY_ENUM::KILOJOULES:              return "kJ";
			case ENERGY_ENUM::MEGAJOULES:              return "MJ";
			case ENERGY_ENUM::GIGAJOULES:              return "GJ";
			case ENERGY_ENUM::WATT_HOURS:              return "Wh";
			case ENERGY_ENUM::KILOWATT_HOURS:          return "kWh";
			case ENERGY_ENUM::CALORIES_THERMOCHEMICAL: return "cal";
			case ENERGY_ENUM::KILOCALORIES:            return "kcal";
			case ENERGY_ENUM::BTU_IT:                  return "BTU";
			case ENERGY_ENUM::ELECTRONVOLTS:           return "eV";
			case ENERGY_ENUM::FOOT_POUNDS_FORCE:      return "ft*lbf";
			default:
				throw std::invalid_argument("Invalid energy unit.");
			}
		}
	};
}