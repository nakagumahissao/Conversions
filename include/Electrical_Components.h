#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Electrical_Components : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::resistance_enum;
		using typename Base::capacitance_enum;
		using typename Base::inductance_enum;
		using Base::Convert;

		static constexpr Results<T> Convert_Resistance(
			T value,
			RESISTANCE_ENUM source_unit,
			RESISTANCE_ENUM target_unit)
		{
			const double src_ohm = Resistance_To_Ohms(source_unit);
			const double dst_ohm = Resistance_To_Ohms(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_ohm) / dst_ohm);

			Results<T> results{};
			results.set_result(
				Resistance_Symbol(source_unit),
				value,
				Resistance_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Capacitance(
			T value,
			CAPACITANCE_ENUM source_unit,
			CAPACITANCE_ENUM target_unit)
		{
			const double src_f = Capacitance_To_Farads(source_unit);
			const double dst_f = Capacitance_To_Farads(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_f) / dst_f);

			Results<T> results{};
			results.set_result(
				Capacitance_Symbol(source_unit),
				value,
				Capacitance_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Inductance(
			T value,
			INDUCTANCE_ENUM source_unit,
			INDUCTANCE_ENUM target_unit)
		{
			const double src_h = Inductance_To_Henries(source_unit);
			const double dst_h = Inductance_To_Henries(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_h) / dst_h);

			Results<T> results{};
			results.set_result(
				Inductance_Symbol(source_unit),
				value,
				Inductance_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Resistance_To_Ohms(RESISTANCE_ENUM unit)
		{
			switch (unit)
			{
			case RESISTANCE_ENUM::MICROOHMS: return 1e-6;
			case RESISTANCE_ENUM::MILLIOHMS: return 1e-3;
			case RESISTANCE_ENUM::OHMS:      return 1.0;
			case RESISTANCE_ENUM::KILOOHMS:  return 1000.0;
			case RESISTANCE_ENUM::MEGAOHMS:  return 1e6;
			default:
				throw std::invalid_argument("Invalid resistance unit.");
			}
		}

		static constexpr const char* Resistance_Symbol(RESISTANCE_ENUM unit)
		{
			switch (unit)
			{
			case RESISTANCE_ENUM::MICROOHMS: return "uOhm";
			case RESISTANCE_ENUM::MILLIOHMS: return "mOhm";
			case RESISTANCE_ENUM::OHMS:      return "Ohm";
			case RESISTANCE_ENUM::KILOOHMS:  return "kOhm";
			case RESISTANCE_ENUM::MEGAOHMS:  return "MOhm";
			default:
				throw std::invalid_argument("Invalid resistance unit.");
			}
		}

		static constexpr double Capacitance_To_Farads(CAPACITANCE_ENUM unit)
		{
			switch (unit)
			{
			case CAPACITANCE_ENUM::PICOFARADS:  return 1e-12;
			case CAPACITANCE_ENUM::NANOFARADS:  return 1e-9;
			case CAPACITANCE_ENUM::MICROFARADS: return 1e-6;
			case CAPACITANCE_ENUM::MILLIFARADS: return 1e-3;
			case CAPACITANCE_ENUM::FARADS:      return 1.0;
			default:
				throw std::invalid_argument("Invalid capacitance unit.");
			}
		}

		static constexpr const char* Capacitance_Symbol(CAPACITANCE_ENUM unit)
		{
			switch (unit)
			{
			case CAPACITANCE_ENUM::PICOFARADS:  return "pF";
			case CAPACITANCE_ENUM::NANOFARADS:  return "nF";
			case CAPACITANCE_ENUM::MICROFARADS: return "uF";
			case CAPACITANCE_ENUM::MILLIFARADS: return "mF";
			case CAPACITANCE_ENUM::FARADS:      return "F";
			default:
				throw std::invalid_argument("Invalid capacitance unit.");
			}
		}

		static constexpr double Inductance_To_Henries(INDUCTANCE_ENUM unit)
		{
			switch (unit)
			{
			case INDUCTANCE_ENUM::NANOHENRIES:  return 1e-9;
			case INDUCTANCE_ENUM::MICROHENRIES: return 1e-6;
			case INDUCTANCE_ENUM::MILLIHENRIES: return 1e-3;
			case INDUCTANCE_ENUM::HENRIES:      return 1.0;
			default:
				throw std::invalid_argument("Invalid inductance unit.");
			}
		}

		static constexpr const char* Inductance_Symbol(INDUCTANCE_ENUM unit)
		{
			switch (unit)
			{
			case INDUCTANCE_ENUM::NANOHENRIES:  return "nH";
			case INDUCTANCE_ENUM::MICROHENRIES: return "uH";
			case INDUCTANCE_ENUM::MILLIHENRIES: return "mH";
			case INDUCTANCE_ENUM::HENRIES:      return "H";
			default:
				throw std::invalid_argument("Invalid inductance unit.");
			}
		}
	};
}