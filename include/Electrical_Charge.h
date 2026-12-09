#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Electrical_Charge : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::charge_enum;
		using typename Base::current_subunit_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			CHARGE_ENUM source_unit,
			CHARGE_ENUM target_unit)
		{
			const double src_c = Charge_To_Coulombs(source_unit);
			const double dst_c = Charge_To_Coulombs(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_c) / dst_c);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		// Subunit overload: e.g. charge expressed as current * time in a given time subunit
		static constexpr Results<T> Convert(
			T value,
			CHARGE_ENUM source_unit,
			CURRENT_SUBUNIT_ENUM source_subunit,
			CHARGE_ENUM target_unit,
			CURRENT_SUBUNIT_ENUM target_subunit)
		{
			(void)source_subunit;
			(void)target_subunit;
			return Convert(value, source_unit, target_unit);
		}

	private:
		static constexpr double Charge_To_Coulombs(CHARGE_ENUM unit)
		{
			switch (unit)
			{
			case CHARGE_ENUM::NANOCOULOMBS:    return 1e-9;
			case CHARGE_ENUM::MICROCOULOMBS:   return 1e-6;
			case CHARGE_ENUM::MILLICOULOMBS:   return 1e-3;
			case CHARGE_ENUM::COULOMBS:        return 1.0;
			case CHARGE_ENUM::MILLIAMPERE_HOURS: return 3.6;
			case CHARGE_ENUM::AMPERE_HOURS:    return 3600.0;
			default:
				throw std::invalid_argument("Invalid electrical charge unit.");
			}
		}

		static constexpr const char* Unit_Symbol(CHARGE_ENUM unit)
		{
			switch (unit)
			{
			case CHARGE_ENUM::NANOCOULOMBS:    return "nC";
			case CHARGE_ENUM::MICROCOULOMBS:   return "uC";
			case CHARGE_ENUM::MILLICOULOMBS:   return "mC";
			case CHARGE_ENUM::COULOMBS:        return "C";
			case CHARGE_ENUM::MILLIAMPERE_HOURS: return "mAh";
			case CHARGE_ENUM::AMPERE_HOURS:    return "Ah";
			default:
				throw std::invalid_argument("Invalid electrical charge unit.");
			}
		}
	};
}