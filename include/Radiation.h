#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Radiation : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert_Absorbed_Dose(
			T value,
			ABSORBED_DOSE_ENUM source_unit,
			ABSORBED_DOSE_ENUM target_unit)
		{
			const double src_gy = Absorbed_Dose_To_Grays(source_unit);
			const double dst_gy = Absorbed_Dose_To_Grays(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_gy) / dst_gy);

			Results<T> results{};
			results.set_result(
				Absorbed_Dose_Symbol(source_unit),
				value,
				Absorbed_Dose_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Equivalent_Dose(
			T value,
			EQUIVALENT_DOSE_ENUM source_unit,
			EQUIVALENT_DOSE_ENUM target_unit)
		{
			const double src_sv = Equivalent_Dose_To_Sieverts(source_unit);
			const double dst_sv = Equivalent_Dose_To_Sieverts(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_sv) / dst_sv);

			Results<T> results{};
			results.set_result(
				Equivalent_Dose_Symbol(source_unit),
				value,
				Equivalent_Dose_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Activity(
			T value,
			ACTIVITY_ENUM source_unit,
			ACTIVITY_ENUM target_unit)
		{
			const double src_bq = Activity_To_Becquerels(source_unit);
			const double dst_bq = Activity_To_Becquerels(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_bq) / dst_bq);

			Results<T> results{};
			results.set_result(
				Activity_Symbol(source_unit),
				value,
				Activity_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double RAD_IN_GRAY = 0.01;
		static constexpr double REM_IN_SIEVERT = 0.01;
		static constexpr double CURIE_IN_BECQUEREL = 3.7e10;

		static constexpr double Absorbed_Dose_To_Grays(ABSORBED_DOSE_ENUM unit)
		{
			switch (unit)
			{
			case ABSORBED_DOSE_ENUM::GRAYS:      return 1.0;
			case ABSORBED_DOSE_ENUM::MILLIGRAYS: return 1e-3;
			case ABSORBED_DOSE_ENUM::RADS:       return RAD_IN_GRAY;
			default:
				throw std::invalid_argument("Invalid absorbed dose unit.");
			}
		}

		static constexpr const char* Absorbed_Dose_Symbol(ABSORBED_DOSE_ENUM unit)
		{
			switch (unit)
			{
			case ABSORBED_DOSE_ENUM::GRAYS:      return "Gy";
			case ABSORBED_DOSE_ENUM::MILLIGRAYS: return "mGy";
			case ABSORBED_DOSE_ENUM::RADS:       return "rad";
			default:
				throw std::invalid_argument("Invalid absorbed dose unit.");
			}
		}

		static constexpr double Equivalent_Dose_To_Sieverts(EQUIVALENT_DOSE_ENUM unit)
		{
			switch (unit)
			{
			case EQUIVALENT_DOSE_ENUM::SIEVERTS:      return 1.0;
			case EQUIVALENT_DOSE_ENUM::MILLISIEVERTS: return 1e-3;
			case EQUIVALENT_DOSE_ENUM::MICROSVEIRTS:  return 1e-6;
			case EQUIVALENT_DOSE_ENUM::REMS:          return REM_IN_SIEVERT;
			default:
				throw std::invalid_argument("Invalid equivalent dose unit.");
			}
		}

		static constexpr const char* Equivalent_Dose_Symbol(EQUIVALENT_DOSE_ENUM unit)
		{
			switch (unit)
			{
			case EQUIVALENT_DOSE_ENUM::SIEVERTS:      return "Sv";
			case EQUIVALENT_DOSE_ENUM::MILLISIEVERTS: return "mSv";
			case EQUIVALENT_DOSE_ENUM::MICROSVEIRTS:  return "uSv";
			case EQUIVALENT_DOSE_ENUM::REMS:          return "rem";
			default:
				throw std::invalid_argument("Invalid equivalent dose unit.");
			}
		}

		static constexpr double Activity_To_Becquerels(ACTIVITY_ENUM unit)
		{
			switch (unit)
			{
			case ACTIVITY_ENUM::BECQUERELS:     return 1.0;
			case ACTIVITY_ENUM::KILOBECQUERELS: return 1e3;
			case ACTIVITY_ENUM::MEGABECQUERELS: return 1e6;
			case ACTIVITY_ENUM::GIGABECQUERELS: return 1e9;
			case ACTIVITY_ENUM::CURIES:         return CURIE_IN_BECQUEREL;
			case ACTIVITY_ENUM::MILLICURIES:    return CURIE_IN_BECQUEREL * 1e-3;
			case ACTIVITY_ENUM::MICROCURIES:    return CURIE_IN_BECQUEREL * 1e-6;
			default:
				throw std::invalid_argument("Invalid activity unit.");
			}
		}

		static constexpr const char* Activity_Symbol(ACTIVITY_ENUM unit)
		{
			switch (unit)
			{
			case ACTIVITY_ENUM::BECQUERELS:     return "Bq";
			case ACTIVITY_ENUM::KILOBECQUERELS: return "kBq";
			case ACTIVITY_ENUM::MEGABECQUERELS: return "MBq";
			case ACTIVITY_ENUM::GIGABECQUERELS: return "GBq";
			case ACTIVITY_ENUM::CURIES:         return "Ci";
			case ACTIVITY_ENUM::MILLICURIES:    return "mCi";
			case ACTIVITY_ENUM::MICROCURIES:    return "uCi";
			default:
				throw std::invalid_argument("Invalid activity unit.");
			}
		}
	};

	template <typename T>
	using radiation = Radiation<T>;
}