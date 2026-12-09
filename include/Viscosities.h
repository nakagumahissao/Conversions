#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Viscosities : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, VISCOSITY_ENUM source_unit, VISCOSITY_ENUM target_unit)
		{
			const bool src_is_dynamic = Is_Dynamic_Unit(source_unit);
			const bool dst_is_dynamic = Is_Dynamic_Unit(target_unit);

			if (src_is_dynamic != dst_is_dynamic)
			{
				throw std::invalid_argument("Cannot convert between dynamic and kinematic viscosity units.");
			}

			if (src_is_dynamic)
			{
				return Convert_Dynamic(value, source_unit, target_unit);
			}

			return Convert_Kinematic(value, source_unit, target_unit);
		}

		static constexpr Results<T> Convert_Dynamic_Viscosity(
			T value,
			VISCOSITY_ENUM source_unit,
			VISCOSITY_ENUM target_unit)
		{
			if (!Is_Dynamic_Unit(source_unit) || !Is_Dynamic_Unit(target_unit))
			{
				throw std::invalid_argument("Invalid dynamic viscosity unit.");
			}

			return Convert_Dynamic(value, source_unit, target_unit);
		}

		static constexpr Results<T> Convert_Kinematic_Viscosity(
			T value,
			VISCOSITY_ENUM source_unit,
			VISCOSITY_ENUM target_unit)
		{
			if (Is_Dynamic_Unit(source_unit) || Is_Dynamic_Unit(target_unit))
			{
				throw std::invalid_argument("Invalid kinematic viscosity unit.");
			}

			return Convert_Kinematic(value, source_unit, target_unit);
		}

	private:
		static constexpr bool Is_Dynamic_Unit(VISCOSITY_ENUM unit)
		{
			switch (unit)
			{
			case VISCOSITY_ENUM::PASCAL_SECONDS:
			case VISCOSITY_ENUM::MILLIPASCAL_SECONDS:
			case VISCOSITY_ENUM::POISE:
			case VISCOSITY_ENUM::CENTIPOISE:
				return true;

			case VISCOSITY_ENUM::SQUARE_METERS_PER_SECOND:
			case VISCOSITY_ENUM::STOKES:
			case VISCOSITY_ENUM::CENTISTOKES:
				return false;

			default:
				throw std::invalid_argument("Invalid viscosity unit.");
			}
		}

		static constexpr Results<T> Convert_Dynamic(T value, VISCOSITY_ENUM source_unit, VISCOSITY_ENUM target_unit)
		{
			const double src_pas = Dynamic_To_Pas(source_unit);
			const double dst_pas = Dynamic_To_Pas(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_pas) / dst_pas);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Kinematic(T value, VISCOSITY_ENUM source_unit, VISCOSITY_ENUM target_unit)
		{
			const double src_m2s = Kinematic_To_M2s(source_unit);
			const double dst_m2s = Kinematic_To_M2s(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_m2s) / dst_m2s);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr double Dynamic_To_Pas(VISCOSITY_ENUM unit)
		{
			switch (unit)
			{
			case VISCOSITY_ENUM::PASCAL_SECONDS:      return 1.0;
			case VISCOSITY_ENUM::MILLIPASCAL_SECONDS: return 1e-3;
			case VISCOSITY_ENUM::POISE:               return 0.1;
			case VISCOSITY_ENUM::CENTIPOISE:          return 1e-3;
			default:
				throw std::invalid_argument("Invalid dynamic viscosity unit.");
			}
		}

		static constexpr double Kinematic_To_M2s(VISCOSITY_ENUM unit)
		{
			switch (unit)
			{
			case VISCOSITY_ENUM::SQUARE_METERS_PER_SECOND: return 1.0;
			case VISCOSITY_ENUM::STOKES:                   return 1e-4;
			case VISCOSITY_ENUM::CENTISTOKES:              return 1e-6;
			default:
				throw std::invalid_argument("Invalid kinematic viscosity unit.");
			}
		}

		static constexpr const char* Unit_Symbol(VISCOSITY_ENUM unit)
		{
			switch (unit)
			{
			case VISCOSITY_ENUM::PASCAL_SECONDS:           return "Pa*s";
			case VISCOSITY_ENUM::MILLIPASCAL_SECONDS:      return "mPa*s";
			case VISCOSITY_ENUM::POISE:                    return "P";
			case VISCOSITY_ENUM::CENTIPOISE:               return "cP";
			case VISCOSITY_ENUM::SQUARE_METERS_PER_SECOND: return "m^2/s";
			case VISCOSITY_ENUM::STOKES:                   return "St";
			case VISCOSITY_ENUM::CENTISTOKES:              return "cSt";
			default:
				throw std::invalid_argument("Invalid viscosity unit.");
			}
		}
	};

	template <typename T>
	using viscosity = Viscosities<T>;
}