#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Pressures : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, PRESSURE_ENUM source_unit, PRESSURE_ENUM target_unit)
		{
			const double src_pa = Pressure_To_Pascals(source_unit);
			const double dst_pa = Pressure_To_Pascals(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_pa) / dst_pa);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double STANDARD_GRAVITY = 9.80665;
		static constexpr double LB_IN_KG = 0.45359237;
		static constexpr double INCH_IN_M = 0.0254;
		static constexpr double ATM_IN_PA = 101325.0;
		static constexpr double PSI_IN_PA = (LB_IN_KG * STANDARD_GRAVITY) / (INCH_IN_M * INCH_IN_M);
		static constexpr double MMHG_IN_PA = ATM_IN_PA / 760.0; // conventional mmHg (1 atm / 760)
		static constexpr double TORR_IN_PA = ATM_IN_PA / 760.0;
		static constexpr double INHG_IN_PA = MMHG_IN_PA / INCH_IN_M;
		static constexpr double INH2O_IN_PA = 999.972 * STANDARD_GRAVITY * INCH_IN_M; // water at 4 C (~249.082 Pa)
		static constexpr double CMH2O_IN_PA = 999.972 * STANDARD_GRAVITY * 0.01;       // water at 4 C (~98.0638 Pa)

		static constexpr double Pressure_To_Pascals(PRESSURE_ENUM unit)
		{
			switch (unit)
			{
			case PRESSURE_ENUM::PASCALS:                  return 1.0;
			case PRESSURE_ENUM::HECTOPASCALS:             return 100.0;
			case PRESSURE_ENUM::KILOPASCALS:              return 1000.0;
			case PRESSURE_ENUM::MEGAPASCALS:              return 1e6;
			case PRESSURE_ENUM::BAR:                      return 1e5;
			case PRESSURE_ENUM::MILLIBAR:                 return 100.0;
			case PRESSURE_ENUM::PSI:                      return PSI_IN_PA;
			case PRESSURE_ENUM::ATMOSPHERES:              return ATM_IN_PA;
			case PRESSURE_ENUM::TECHNICAL_ATMOSPHERES:    return STANDARD_GRAVITY * 10000.0; // 1 kgf/cm^2 = 98066.5 Pa
			case PRESSURE_ENUM::MILLIMETERS_OF_MERCURY:   return MMHG_IN_PA;
			case PRESSURE_ENUM::TORR:                     return TORR_IN_PA;
			case PRESSURE_ENUM::INCHES_OF_MERCURY:        return INHG_IN_PA;
			case PRESSURE_ENUM::INCHES_OF_WATER:          return INH2O_IN_PA;
			case PRESSURE_ENUM::CENTIMETERS_OF_WATER:     return CMH2O_IN_PA;
			default:
				throw std::invalid_argument("Invalid pressure unit.");
			}
		}

		static constexpr const char* Unit_Symbol(PRESSURE_ENUM unit)
		{
			switch (unit)
			{
			case PRESSURE_ENUM::PASCALS:                  return "Pa";
			case PRESSURE_ENUM::HECTOPASCALS:             return "hPa";
			case PRESSURE_ENUM::KILOPASCALS:              return "kPa";
			case PRESSURE_ENUM::MEGAPASCALS:              return "MPa";
			case PRESSURE_ENUM::BAR:                      return "bar";
			case PRESSURE_ENUM::MILLIBAR:                 return "mbar";
			case PRESSURE_ENUM::PSI:                      return "psi";
			case PRESSURE_ENUM::ATMOSPHERES:              return "atm";
			case PRESSURE_ENUM::TECHNICAL_ATMOSPHERES:    return "at";
			case PRESSURE_ENUM::MILLIMETERS_OF_MERCURY:   return "mmHg";
			case PRESSURE_ENUM::TORR:                     return "Torr";
			case PRESSURE_ENUM::INCHES_OF_MERCURY:        return "inHg";
			case PRESSURE_ENUM::INCHES_OF_WATER:          return "inH2O";
			case PRESSURE_ENUM::CENTIMETERS_OF_WATER:     return "cmH2O";
			default:
				throw std::invalid_argument("Invalid pressure unit.");
			}
		}
	};

	template <typename T>
	using pressures = Pressures<T>;
}