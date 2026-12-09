#pragma once

#include <type_traits>
#include <utility>
#include "Results.h"

namespace nakaguma::math::conversions
{
	// =========================================================================
	// Unit Enums
	// =========================================================================

	enum class ACCELERATION_ENUM
	{
		METERS_PER_SECOND_SQUARED,
		CENTIMETERS_PER_SECOND_SQUARED,
		STANDARD_GRAVITY,
		FEET_PER_SECOND_SQUARED,
		INCHES_PER_SECOND_SQUARED
	};

	enum class ANGLE_ENUM
	{
		RADIANS,
		DEGREES,
		GRADIANS,
		ARCMINUTES,
		ARCSECONDS,
		REVOLUTIONS
	};

	enum class AREA_ENUM
	{
		SQUARE_CENTIMETERS,
		SQUARE_METERS,
		SQUARE_KILOMETERS,
		SQUARE_INCHES,
		SQUARE_FEET,
		HECTARES,
		ACRES
	};

	enum class DENSITY_ENUM
	{
		KILOGRAMS_PER_CUBIC_METER,
		GRAMS_PER_CUBIC_CENTIMETER,
		GRAMS_PER_LITER,
		POUNDS_PER_CUBIC_FOOT,
		POUNDS_PER_CUBIC_INCH,
		POUNDS_PER_US_GALLON
	};

	enum class DATA_SIZE_ENUM
	{
		BITS,
		BYTES,
		KILOBITS,
		MEGABITS,
		GIGABITS,
		KILOBYTES_SI,
		MEGABYTES_SI,
		GIGABYTES_SI,
		TERABYTES_SI,
		KIBIBYTES,
		MEBIBYTES,
		GIBIBYTES,
		TEBIBYTES
	};

	enum class DISTANCE_ENUM
	{
		CENTIMETERS,
		METERS,
		KILOMETERS,
		INCHES,
		FEET,
		MILES
	};

	enum class RESISTANCE_ENUM
	{
		MICROOHMS,
		MILLIOHMS,
		OHMS,
		KILOOHMS,
		MEGAOHMS
	};

	enum class CAPACITANCE_ENUM
	{
		PICOFARADS,
		NANOFARADS,
		MICROFARADS,
		MILLIFARADS,
		FARADS
	};

	enum class INDUCTANCE_ENUM
	{
		NANOHENRIES,
		MICROHENRIES,
		MILLIHENRIES,
		HENRIES
	};

	enum class CHARGE_ENUM
	{
		NANOCOULOMBS,
		MICROCOULOMBS,
		MILLICOULOMBS,
		COULOMBS,
		MILLIAMPERE_HOURS,
		AMPERE_HOURS
	};

	enum class CURRENT_ENUM
	{
		NANOAMPERES,
		MICROAMPERES,
		MILLIAMPERES,
		AMPERES,
		KILOAMPERES
	};

	enum class ENERGY_ENUM
	{
		JOULES,
		KILOJOULES,
		MEGAJOULES,
		GIGAJOULES,
		WATT_HOURS,
		KILOWATT_HOURS,
		CALORIES_THERMOCHEMICAL,
		KILOCALORIES,
		BTU_IT,
		ELECTRONVOLTS,
		FOOT_POUNDS_FORCE
	};

	enum class FLOW_RATE_ENUM
	{
		CUBIC_METERS_PER_SECOND,
		CUBIC_METERS_PER_MINUTE,
		CUBIC_METERS_PER_HOUR,
		LITERS_PER_SECOND,
		LITERS_PER_MINUTE,
		LITERS_PER_HOUR,
		CUBIC_FEET_PER_SECOND,
		CUBIC_FEET_PER_MINUTE,
		CUBIC_FEET_PER_HOUR,
		US_GALLONS_PER_SECOND,
		US_GALLONS_PER_MINUTE,
		US_GALLONS_PER_HOUR,
		IMPERIAL_GALLONS_PER_MINUTE,
		IMPERIAL_GALLONS_PER_HOUR
	};

	enum class FORCE_ENUM
	{
		MICRONEWTONS,
		MILLINEWTONS,
		NEWTONS,
		KILONEWTONS,
		MEGANEWTONS,
		DYNES,
		KILOGRAM_FORCE,
		POUND_FORCE,
		OUNCE_FORCE,
		KIPS
	};

	enum class FREQUENCY_ENUM
	{
		MILLIHERTZ,
		HERTZ,
		KILOHERTZ,
		MEGAHERTZ,
		GIGAHERTZ,
		REVOLUTIONS_PER_MINUTE
	};

	enum class FUEL_ECONOMY_ENUM
	{
		KILOMETERS_PER_LITER,
		MILES_PER_US_GALLON,
		MILES_PER_IMPERIAL_GALLON,
		LITERS_PER_100_KILOMETERS
	};

	enum class ILLUMINANCE_ENUM
	{
		LUX,
		KILOLUX,
		PHOT,
		FOOT_CANDLES
	};

	enum class MASS_ENUM
	{
		MICROGRAMS,
		MILLIGRAMS,
		GRAMS,
		KILOGRAMS,
		METRIC_TONS,
		OUNCES,
		POUNDS,
		STONES,
		US_SHORT_TONS,
		IMPERIAL_LONG_TONS,
		SLUGS
	};

	enum class POWER_ENUM
	{
		MICROWATTS,
		MILLIWATTS,
		WATTS,
		KILOWATTS,
		MEGAWATTS,
		GIGAWATTS,
		HORSEPOWER_MECHANICAL,
		HORSEPOWER_METRIC,
		BTU_PER_HOUR
	};

	enum class PRESSURE_ENUM
	{
		PASCALS,
		HECTOPASCALS,
		KILOPASCALS,
		MEGAPASCALS,
		BAR,
		MILLIBAR,
		PSI,
		ATMOSPHERES,
		TECHNICAL_ATMOSPHERES,
		MILLIMETERS_OF_MERCURY,
		TORR,
		INCHES_OF_MERCURY,
		INCHES_OF_WATER,
		CENTIMETERS_OF_WATER
	};

	enum class ABSORBED_DOSE_ENUM
	{
		GRAYS,
		MILLIGRAYS,
		RADS
	};

	enum class EQUIVALENT_DOSE_ENUM
	{
		SIEVERTS,
		MILLISIEVERTS,
		MICROSVEIRTS,
		REMS
	};

	enum class ACTIVITY_ENUM
	{
		BECQUERELS,
		KILOBECQUERELS,
		MEGABECQUERELS,
		GIGABECQUERELS,
		CURIES,
		MILLICURIES,
		MICROCURIES
	};

	enum class SOUND_PRESSURE_ENUM
	{
		PASCALS,
		DB_SPL
	};

	enum class SOUND_POWER_ENUM
	{
		WATTS,
		DB_SWL
	};

	enum class TEMP_UNIT_ENUM
	{
		FAHRENHEIT,
		CELSIUS,
		KELVIN
	};

	enum class TIME_CONVERSIONS_ENUM
	{
		NANOSECONDS,
		MICROSECONDS,
		MILLISECONDS,
		SECONDS,
		MINUTES,
		HOURS,
		DAYS,
		WEEKS,
		YEARS_JULIAN
	};

	enum class TORQUE_ENUM
	{
		NEWTON_METERS,
		KILOGRAM_FORCE_METERS,
		POUND_FORCE_FEET,
		POUND_FORCE_INCHES
	};

	enum class VELOCITY_ENUM
	{
		CENTIMETERS_PER_SECOND,
		METERS_PER_SECOND,
		KILOMETERS_PER_HOUR,
		INCHES_PER_SECOND,
		FEET_PER_SECOND,
		MILES_PER_HOUR,
		KNOTS
	};

	enum class VISCOSITY_ENUM
	{
		PASCAL_SECONDS,
		MILLIPASCAL_SECONDS,
		POISE,
		CENTIPOISE,
		SQUARE_METERS_PER_SECOND,
		STOKES,
		CENTISTOKES
	};

	enum class VOLTAGE_ENUM
	{
		MICROVOLTS,
		MILLIVOLTS,
		VOLTS,
		KILOVOLTS,
		MEGAVOLTS
	};

	enum class VOLUME_ENUM
	{
		CUBIC_MILLIMETERS,
		CUBIC_CENTIMETERS,
		CUBIC_METERS,
		CUBIC_INCHES,
		CUBIC_FEET,
		MILLILITERS,
		DECILITERS,
		LITERS,
		TEASPOONS,
		TABLESPOONS,
		FLUID_OUNCES,
		CUPS,
		PINTS,
		QUARTS,
		GALLONS
	};

	// =========================================================================
	// Subunit / Denominator / Reference Enums
	// =========================================================================

	enum class TIME_SUBUNIT_ENUM
	{
		SECOND,
		MINUTE,
		HOUR
	};

	enum class CURRENT_SUBUNIT_ENUM
	{
		MILLIAMPERE
	};

	enum class POWER_SUBUNIT_ENUM
	{
		KILOWATT
	};

	enum class VOLUME_SUBUNIT_ENUM
	{
		LITER,
		US_GALLON,
		IMPERIAL_GALLON
	};

	enum class DISTANCE_SUBUNIT_ENUM
	{
		HUNDRED_KILOMETERS
	};

	// =========================================================================
	// Forward Declarations of Derived Converters
	// =========================================================================

	template <typename T> class Acceleration;
	template <typename T> class Angles;
	template <typename T> class Areas;
	template <typename T> class Density;
	template <typename T> class Digital_Data;
	template <typename T> class Distances;
	template <typename T> class Electrical_Components;
	template <typename T> class Electrical_Charge;
	template <typename T> class Electric_Current;
	template <typename T> class Energy;
	template <typename T> class Flow_Rate;
	template <typename T> class Forces;
	template <typename T> class Frequencies;
	template <typename T> class Fuel_Economy;
	template <typename T> class Illuminance;
	template <typename T> class Masses;
	template <typename T> class Power;
	template <typename T> class Pressures;
	template <typename T> class Radiation;
	template <typename T> class Sound_Acoustics;
	template <typename T> class Temperatures;
	template <typename T> class Time_Conversions;
	template <typename T> class Torque;
	template <typename T> class Velocities;
	template <typename T> class Viscosities;
	template <typename T> class Voltages;
	template <typename T> class Volumes;

	// =========================================================================
	// Conversion Base Class (C++23)
	// =========================================================================

	template <typename T>
	class ConversionBase
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using acceleration_enum = ACCELERATION_ENUM;
		using angle_enum = ANGLE_ENUM;
		using area_enum = AREA_ENUM;
		using density_enum = DENSITY_ENUM;
		using data_size_enum = DATA_SIZE_ENUM;
		using distance_enum = DISTANCE_ENUM;
		using resistance_enum = RESISTANCE_ENUM;
		using capacitance_enum = CAPACITANCE_ENUM;
		using inductance_enum = INDUCTANCE_ENUM;
		using charge_enum = CHARGE_ENUM;
		using current_enum = CURRENT_ENUM;
		using energy_enum = ENERGY_ENUM;
		using flow_rate_enum = FLOW_RATE_ENUM;
		using force_enum = FORCE_ENUM;
		using frequency_enum = FREQUENCY_ENUM;
		using fuel_economy_enum = FUEL_ECONOMY_ENUM;
		using illuminance_enum = ILLUMINANCE_ENUM;
		using mass_enum = MASS_ENUM;
		using power_enum = POWER_ENUM;
		using pressure_enum = PRESSURE_ENUM;
		using absorbed_dose_enum = ABSORBED_DOSE_ENUM;
		using equivalent_dose_enum = EQUIVALENT_DOSE_ENUM;
		using activity_enum = ACTIVITY_ENUM;
		using sound_pressure_enum = SOUND_PRESSURE_ENUM;
		using sound_power_enum = SOUND_POWER_ENUM;
		using temp_unit_enum = TEMP_UNIT_ENUM;
		using time_conversions_enum = TIME_CONVERSIONS_ENUM;
		using torque_enum = TORQUE_ENUM;
		using velocity_enum = VELOCITY_ENUM;
		using viscosity_enum = VISCOSITY_ENUM;
		using voltage_enum = VOLTAGE_ENUM;
		using volume_enum = VOLUME_ENUM;

		using time_subunit_enum = TIME_SUBUNIT_ENUM;
		using current_subunit_enum = CURRENT_SUBUNIT_ENUM;
		using power_subunit_enum = POWER_SUBUNIT_ENUM;
		using volume_subunit_enum = VOLUME_SUBUNIT_ENUM;
		using distance_subunit_enum = DISTANCE_SUBUNIT_ENUM;

		template <typename SourceEnum, typename TargetEnum>
		static constexpr Results<T> Convert(T value, SourceEnum source_unit, TargetEnum target_unit)
		{
			if constexpr (std::is_same_v<SourceEnum, ACCELERATION_ENUM> &&
				std::is_same_v<TargetEnum, ACCELERATION_ENUM>)
			{
				return Acceleration<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ANGLE_ENUM> &&
				std::is_same_v<TargetEnum, ANGLE_ENUM>)
			{
				return Angles<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, AREA_ENUM> &&
				std::is_same_v<TargetEnum, AREA_ENUM>)
			{
				return Areas<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, DENSITY_ENUM> &&
				std::is_same_v<TargetEnum, DENSITY_ENUM>)
			{
				return Density<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, DATA_SIZE_ENUM> &&
				std::is_same_v<TargetEnum, DATA_SIZE_ENUM>)
			{
				return Digital_Data<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, DISTANCE_ENUM> &&
				std::is_same_v<TargetEnum, DISTANCE_ENUM>)
			{
				return Distances<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, RESISTANCE_ENUM> &&
				std::is_same_v<TargetEnum, RESISTANCE_ENUM>)
			{
				return Electrical_Components<T>::Convert_Resistance(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, CAPACITANCE_ENUM> &&
				std::is_same_v<TargetEnum, CAPACITANCE_ENUM>)
			{
				return Electrical_Components<T>::Convert_Capacitance(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, INDUCTANCE_ENUM> &&
				std::is_same_v<TargetEnum, INDUCTANCE_ENUM>)
			{
				return Electrical_Components<T>::Convert_Inductance(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, CHARGE_ENUM> &&
				std::is_same_v<TargetEnum, CHARGE_ENUM>)
			{
				return Electrical_Charge<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, CURRENT_ENUM> &&
				std::is_same_v<TargetEnum, CURRENT_ENUM>)
			{
				return Electric_Current<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ENERGY_ENUM> &&
				std::is_same_v<TargetEnum, ENERGY_ENUM>)
			{
				return Energy<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, FLOW_RATE_ENUM> &&
				std::is_same_v<TargetEnum, FLOW_RATE_ENUM>)
			{
				return Flow_Rate<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, FORCE_ENUM> &&
				std::is_same_v<TargetEnum, FORCE_ENUM>)
			{
				return Forces<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, FREQUENCY_ENUM> &&
				std::is_same_v<TargetEnum, FREQUENCY_ENUM>)
			{
				return Frequencies<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, FUEL_ECONOMY_ENUM> &&
				std::is_same_v<TargetEnum, FUEL_ECONOMY_ENUM>)
			{
				return Fuel_Economy<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ILLUMINANCE_ENUM> &&
				std::is_same_v<TargetEnum, ILLUMINANCE_ENUM>)
			{
				return Illuminance<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, MASS_ENUM> &&
				std::is_same_v<TargetEnum, MASS_ENUM>)
			{
				return Masses<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, POWER_ENUM> &&
				std::is_same_v<TargetEnum, POWER_ENUM>)
			{
				return Power<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, PRESSURE_ENUM> &&
				std::is_same_v<TargetEnum, PRESSURE_ENUM>)
			{
				return Pressures<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ABSORBED_DOSE_ENUM> &&
				std::is_same_v<TargetEnum, ABSORBED_DOSE_ENUM>)
			{
				return Radiation<T>::Convert_Absorbed_Dose(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, EQUIVALENT_DOSE_ENUM> &&
				std::is_same_v<TargetEnum, EQUIVALENT_DOSE_ENUM>)
			{
				return Radiation<T>::Convert_Equivalent_Dose(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ACTIVITY_ENUM> &&
				std::is_same_v<TargetEnum, ACTIVITY_ENUM>)
			{
				return Radiation<T>::Convert_Activity(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, SOUND_PRESSURE_ENUM> &&
				std::is_same_v<TargetEnum, SOUND_PRESSURE_ENUM>)
			{
				return Sound_Acoustics<T>::Convert_Sound_Pressure(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, SOUND_POWER_ENUM> &&
				std::is_same_v<TargetEnum, SOUND_POWER_ENUM>)
			{
				return Sound_Acoustics<T>::Convert_Sound_Power(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, TEMP_UNIT_ENUM> &&
				std::is_same_v<TargetEnum, TEMP_UNIT_ENUM>)
			{
				return Temperatures<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, TIME_CONVERSIONS_ENUM> &&
				std::is_same_v<TargetEnum, TIME_CONVERSIONS_ENUM>)
			{
				return Time_Conversions<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, TORQUE_ENUM> &&
				std::is_same_v<TargetEnum, TORQUE_ENUM>)
			{
				return Torque<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, VELOCITY_ENUM> &&
				std::is_same_v<TargetEnum, VELOCITY_ENUM>)
			{
				return Velocities<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, VISCOSITY_ENUM> &&
				std::is_same_v<TargetEnum, VISCOSITY_ENUM>)
			{
				return Viscosities<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, VOLTAGE_ENUM> &&
				std::is_same_v<TargetEnum, VOLTAGE_ENUM>)
			{
				return Voltages<T>::Convert(value, source_unit, target_unit);
			}
			else if constexpr (std::is_same_v<SourceEnum, VOLUME_ENUM> &&
				std::is_same_v<TargetEnum, VOLUME_ENUM>)
			{
				return Volumes<T>::Convert(value, source_unit, target_unit);
			}
			else
			{
				static_assert(
					!std::is_same_v<SourceEnum, SourceEnum>,
					"Unsupported or mismatched source and target enum types in ConversionBase::Convert.");
				std::unreachable();
			}
		}

		template <typename SourceEnum, typename SourceSubEnum, typename TargetEnum, typename TargetSubEnum>
		static constexpr Results<T> Convert(
			T value,
			SourceEnum source_unit,
			SourceSubEnum source_subunit,
			TargetEnum target_unit,
			TargetSubEnum target_subunit)
		{
			if constexpr (std::is_same_v<SourceEnum, FLOW_RATE_ENUM> &&
				std::is_same_v<SourceSubEnum, TIME_SUBUNIT_ENUM> &&
				std::is_same_v<TargetEnum, FLOW_RATE_ENUM> &&
				std::is_same_v<TargetSubEnum, TIME_SUBUNIT_ENUM>)
			{
				return Flow_Rate<T>::Convert(value, source_unit, source_subunit, target_unit, target_subunit);
			}
			else if constexpr (std::is_same_v<SourceEnum, CHARGE_ENUM> &&
				std::is_same_v<SourceSubEnum, CURRENT_SUBUNIT_ENUM> &&
				std::is_same_v<TargetEnum, CHARGE_ENUM> &&
				std::is_same_v<TargetSubEnum, CURRENT_SUBUNIT_ENUM>)
			{
				return Electrical_Charge<T>::Convert(value, source_unit, source_subunit, target_unit, target_subunit);
			}
			else if constexpr (std::is_same_v<SourceEnum, ENERGY_ENUM> &&
				std::is_same_v<SourceSubEnum, POWER_SUBUNIT_ENUM> &&
				std::is_same_v<TargetEnum, ENERGY_ENUM> &&
				std::is_same_v<TargetSubEnum, POWER_SUBUNIT_ENUM>)
			{
				return Energy<T>::Convert(value, source_unit, source_subunit, target_unit, target_subunit);
			}
			else if constexpr (std::is_same_v<SourceEnum, FREQUENCY_ENUM> &&
				std::is_same_v<SourceSubEnum, TIME_SUBUNIT_ENUM> &&
				std::is_same_v<TargetEnum, FREQUENCY_ENUM> &&
				std::is_same_v<TargetSubEnum, TIME_SUBUNIT_ENUM>)
			{
				return Frequencies<T>::Convert(value, source_unit, source_subunit, target_unit, target_subunit);
			}
			else if constexpr (std::is_same_v<SourceEnum, VELOCITY_ENUM> &&
				std::is_same_v<SourceSubEnum, TIME_SUBUNIT_ENUM> &&
				std::is_same_v<TargetEnum, VELOCITY_ENUM> &&
				std::is_same_v<TargetSubEnum, TIME_SUBUNIT_ENUM>)
			{
				return Velocities<T>::Convert(value, source_unit, source_subunit, target_unit, target_subunit);
			}
			else
			{
				static_assert(
					!std::is_same_v<SourceEnum, SourceEnum>,
					"Unsupported subunit conversion combination in ConversionBase::Convert.");
				std::unreachable();
			}
		}

	protected:
		ConversionBase() = default;
		~ConversionBase() = default;
	};
}