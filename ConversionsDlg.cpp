
// ConversionsDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "Conversions.h"
#include "ConversionsDlg.h"
#include "afxdialogex.h"

#include "Acceleration.h"
#include "Angles.h"
#include "Areas.h"
#include "Densities.h"
#include "Digital_Data.h"
#include "Distances.h"
#include "Electrical_Components.h"
#include "Electrical_Charge.h"
#include "Electric_Current.h"
#include "Energy.h"
#include "Flow_Rate.h"
#include "Forces.h"
#include "Frequencies.h"
#include "Fuel_Economy.h"
#include "Illuminance.h"
#include "Masses.h"
#include "Power.h"
#include "Pressures.h"
#include "Radiation.h"
#include "Results.h"
#include "Sound_Acoustics.h"
#include "standarddeviation.h"
#include "Temperatures.h"
#include "Time_Conversions.h"
#include "Torque.h"
#include "Velocities.h"
#include "Viscosities.h"
#include "Voltages.h"
#include "Volumes.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

namespace
{
	std::vector<LPCTSTR> GetUnitsForCategory(Category cat)
	{
		switch (cat)
		{
		case Category::Acceleration:
			return {
				_T("Meters per Second Squared (m/s^2)"),
				_T("Centimeters per Second Squared (Gal)"),
				_T("Standard Gravity (g)"),
				_T("Feet per Second Squared (ft/s^2)"),
				_T("Inches per Second Squared (in/s^2)")
			};

		case Category::Angle:
			return {
				_T("Radians"),
				_T("Degrees"),
				_T("Gradians"),
				_T("Arcminutes"),
				_T("Arcseconds"),
				_T("Revolutions")
			};

		case Category::Area:
			return {
				_T("Square Centimeters"),
				_T("Square Meters"),
				_T("Square Kilometers"),
				_T("Square Inches"),
				_T("Square Feet"),
				_T("Hectares"),
				_T("Acres")
			};

		case Category::Density:
			return {
				_T("Kilograms per Cubic Meter (kg/m^3)"),
				_T("Grams per Cubic Centimeter (g/cm^3)"),
				_T("Grams per Liter (g/L)"),
				_T("Pounds per Cubic Foot (lb/ft^3)"),
				_T("Pounds per Cubic Inch (lb/in^3)"),
				_T("Pounds per US Gallon (lb/gal)")
			};

		case Category::DigitalData:
			return {
				_T("Bits (bit)"),
				_T("Bytes (B)"),
				_T("Kilobits (kb)"),
				_T("Megabits (Mb)"),
				_T("Gigabits (Gb)"),
				_T("Kilobytes SI (kB)"),
				_T("Megabytes SI (MB)"),
				_T("Gigabytes SI (GB)"),
				_T("Terabytes SI (TB)"),
				_T("Kibibytes (KiB)"),
				_T("Mebibytes (MiB)"),
				_T("Gibibytes (GiB)"),
				_T("Tebibytes (TiB)")
			};

		case Category::Distance:
			return {
				_T("Centimeters (cm)"),
				_T("Meters (m)"),
				_T("Kilometers (km)"),
				_T("Inches (in)"),
				_T("Feet (ft)"),
				_T("Miles (mi)")
			};

		case Category::Resistance:
			return {
				_T("Microohms (uOhm)"),
				_T("Milliohms (mOhm)"),
				_T("Ohms (Ohm)"),
				_T("Kiloohms (kOhm)"),
				_T("Megaohms (MOhm)")
			};

		case Category::Capacitance:
			return {
				_T("Picofarads (pF)"),
				_T("Nanofarads (nF)"),
				_T("Microfarads (uF)"),
				_T("Millifarads (mF)"),
				_T("Farads (F)")
			};

		case Category::Inductance:
			return {
				_T("Nanohenries (nH)"),
				_T("Microhenries (uH)"),
				_T("Millihenries (mH)"),
				_T("Henries (H)")
			};

		case Category::ElectricalCharge:
			return {
				_T("Nanocoulombs (nC)"),
				_T("Microcoulombs (uC)"),
				_T("Millicoulombs (mC)"),
				_T("Coulombs (C)"),
				_T("Milliampere Hours (mAh)"),
				_T("Ampere Hours (Ah)")
			};

		case Category::ElectricalCurrent:
			return {
				_T("Nanoamperes (nA)"),
				_T("Microamperes (uA)"),
				_T("Milliamperes (mA)"),
				_T("Amperes (A)"),
				_T("Kiloamperes (kA)")
			};

		case Category::Energy:
			return {
				_T("Joules (J)"),
				_T("Kilojoules (kJ)"),
				_T("Megajoules (MJ)"),
				_T("Gigajoules (GJ)"),
				_T("Watt Hours (Wh)"),
				_T("Kilowatt Hours (kWh)"),
				_T("Calories, Thermochemical (cal)"),
				_T("Kilocalories (kcal)"),
				_T("BTU, International Table (BTU)"),
				_T("Electronvolts (eV)"),
				_T("Foot-Pounds Force (ft*lbf)")
			};

		case Category::FlowRate:
			return {
				_T("Cubic Meters per Second (m^3/s)"),
				_T("Cubic Meters per Hour (m^3/h)"),
				_T("Liters per Second (L/s)"),
				_T("Liters per Minute (L/min)"),
				_T("Liters per Hour (L/h)"),
				_T("Cubic Feet per Minute (CFM)"),
				_T("US Gallons per Minute (GPM)"),
				_T("US Gallons per Hour (GPH)")
			};

		case Category::Force:
			return {
				_T("Micronewtons (uN)"),
				_T("Millinewtons (mN)"),
				_T("Newtons (N)"),
				_T("Kilonewtons (kN)"),
				_T("Meganewtons (MN)"),
				_T("Dynes (dyn)"),
				_T("Kilogram-Force (kgf)"),
				_T("Pound-Force (lbf)"),
				_T("Ounce-Force (ozf)"),
				_T("Kips (kip)")
			};

		case Category::Frequency:
			return {
				_T("Millihertz (mHz)"),
				_T("Hertz (Hz)"),
				_T("Kilohertz (kHz)"),
				_T("Megahertz (MHz)"),
				_T("Gigahertz (GHz)"),
				_T("Revolutions per Minute (RPM)")
			};

		case Category::FuelEconomy:
			return {
				_T("Kilometers per Liter (km/L)"),
				_T("Miles per US Gallon (mpg US)"),
				_T("Miles per Imperial Gallon (mpg Imp)"),
				_T("Liters per 100 Kilometers (L/100km)")
			};

		case Category::Illuminance:
			return {
				_T("Lux (lx)"),
				_T("Kilolux (klx)"),
				_T("Phot (ph)"),
				_T("Foot-Candles (fc)")
			};

		case Category::Mass:
			return {
				_T("Micrograms (ug)"),
				_T("Milligrams (mg)"),
				_T("Grams (g)"),
				_T("Kilograms (kg)"),
				_T("Metric Tons (t)"),
				_T("Ounces (oz)"),
				_T("Pounds (lb)"),
				_T("Stones (st)"),
				_T("US Short Tons (ton)"),
				_T("Imperial Long Tons (long ton)"),
				_T("Slugs (slug)")
			};

		case Category::Power:
			return {
				_T("Microwatts (uW)"),
				_T("Milliwatts (mW)"),
				_T("Watts (W)"),
				_T("Kilowatts (kW)"),
				_T("Megawatts (MW)"),
				_T("Gigawatts (GW)"),
				_T("Horsepower, Mechanical (hp)"),
				_T("Horsepower, Metric (PS)"),
				_T("BTU per Hour (BTU/h)")
			};

		case Category::Pressure:
			return {
				_T("Pascals (Pa)"),
				_T("Hectopascals (hPa)"),
				_T("Kilopascals (kPa)"),
				_T("Megapascals (MPa)"),
				_T("Bar (bar)"),
				_T("Millibar (mbar)"),
				_T("PSI (psi)"),
				_T("Atmospheres (atm)"),
				_T("Technical Atmospheres (at)"),
				_T("Millimeters of Mercury (mmHg)"),
				_T("Torr (Torr)"),
				_T("Inches of Mercury (inHg)"),
				_T("Inches of Water (inH2O)"),
				_T("Centimeters of Water (cmH2O)")
			};

		case Category::AbsorbedDose:
			return {
				_T("Grays (Gy)"),
				_T("Milligrays (mGy)"),
				_T("Rads (rad)")
			};

		case Category::EquivalentDose:
			return {
				_T("Sieverts (Sv)"),
				_T("Millisieverts (mSv)"),
				_T("Microsieverts (uSv)"),
				_T("Rems (rem)")
			};

		case Category::Activity:
			return {
				_T("Becquerels (Bq)"),
				_T("Kilobecquerels (kBq)"),
				_T("Megabecquerels (MBq)"),
				_T("Gigabecquerels (GBq)"),
				_T("Curies (Ci)"),
				_T("Millicuries (mCi)"),
				_T("Microcuries (uCi)")
			};

		case Category::SoundPressure:
			return {
				_T("Pascals (Pa)"),
				_T("Sound Pressure Level (dB SPL)")
			};

		case Category::SoundPower:
			return {
				_T("Watts (W)"),
				_T("Sound Power Level (dB SWL)")
			};

		case Category::Temperatures:
			return {
				_T("Fahrenheit (F)"),
				_T("Celsius (C)"),
				_T("Kelvin (K)")
			};

		case Category::TimeConversion:
			return {
				_T("Nanoseconds (ns)"),
				_T("Microseconds (us)"),
				_T("Milliseconds (ms)"),
				_T("Seconds (s)"),
				_T("Minutes (min)"),
				_T("Hours (h)"),
				_T("Days (d)"),
				_T("Weeks (wk)"),
				_T("Julian Years (yr)")
			};

		case Category::Torque:
			return {
				_T("Newton Meters (N*m)"),
				_T("Kilogram-Force Meters (kgf*m)"),
				_T("Pound-Force Feet (lbf*ft)"),
				_T("Pound-Force Inches (lbf*in)")
			};

		case Category::Velocity:
			return {
				_T("Centimeters per Second (cm/s)"),
				_T("Meters per Second (m/s)"),
				_T("Kilometers per Hour (km/h)"),
				_T("Inches per Second (in/s)"),
				_T("Feet per Second (ft/s)"),
				_T("Miles per Hour (mph)"),
				_T("Knots (kn)")
			};

		case Category::DynamicViscosity:
			return {
				_T("Pascal Seconds (Pa*s)"),
				_T("Millipascal Seconds (mPa*s)"),
				_T("Poise (P)"),
				_T("Centipoise (cP)")
			};

		case Category::KinematicViscosity:
			return {
				_T("Square Meters per Second (m^2/s)"),
				_T("Stokes (St)"),
				_T("Centistokes (cSt)")
			};

		case Category::Voltage:
			return {
				_T("Microvolts (uV)"),
				_T("Millivolts (mV)"),
				_T("Volts (V)"),
				_T("Kilovolts (kV)"),
				_T("Megavolts (MV)")
			};

		case Category::Volume:
			return {
				_T("Cubic Millimeters (mm^3)"),
				_T("Cubic Centimeters (cm^3)"),
				_T("Cubic Meters (m^3)"),
				_T("Cubic Inches (in^3)"),
				_T("Cubic Feet (ft^3)"),
				_T("Milliliters (mL)"),
				_T("Deciliters (dL)"),
				_T("Liters (L)"),
				_T("Teaspoons (tsp)"),
				_T("Tablespoons (tbsp)"),
				_T("Fluid Ounces (fl oz)"),
				_T("Cups (cup)"),
				_T("Pints (pt)"),
				_T("Quarts (qt)"),
				_T("Gallons (gal)")
			};
		default:
			return {};
		}
	}
}


// CConversionsDlg dialog

CConversionsDlg::CConversionsDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CONVERSIONS_DIALOG, pParent)
	, mv_Value(0)
	, mv_Results(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
}

void CConversionsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_UNITS1, m_Categories);
	DDX_Control(pDX, IDC_COMBO_UNITS2, m_SourceUnit);
	DDX_Control(pDX, IDC_COMBO_UNITS3, m_TargetUnit);
	DDX_Text(pDX, IDC_EDIT_VALUE, mv_Value);
	DDV_MinMaxDouble(pDX, mv_Value, 0, DBL_MAX);
	DDX_Text(pDX, IDC_EDIT_RESULTS, mv_Results);
}

BEGIN_MESSAGE_MAP(CConversionsDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	
	ON_CBN_SELCHANGE(IDC_COMBO_UNITS1, &CConversionsDlg::OnCbnSelchangeComboCategory)
	ON_CBN_SELCHANGE(IDC_COMBO_UNITS2, &CConversionsDlg::OnCbnSelchangeComboSourceUnit)
	ON_BN_CLICKED(IDC_BUTTON_CONVERT, &CConversionsDlg::OnBnClickedButtonConvert)
END_MESSAGE_MAP()


// CConversionsDlg message handlers

BOOL CConversionsDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// Clear the Category Combo box and add the categories
	m_Categories.ResetContent();

	m_Categories.AddString(_T("Absorbed Dose"));
	m_Categories.AddString(_T("Acceleration"));
	m_Categories.AddString(_T("Activity"));
	m_Categories.AddString(_T("Angle"));
	m_Categories.AddString(_T("Area"));
	m_Categories.AddString(_T("Capacitance"));
	m_Categories.AddString(_T("Density"));
	m_Categories.AddString(_T("Digital Data"));
	m_Categories.AddString(_T("Distance"));
	m_Categories.AddString(_T("Dynamic Viscosity"));
	m_Categories.AddString(_T("Electrical Charge"));
	m_Categories.AddString(_T("Electrical Current"));
	m_Categories.AddString(_T("Energy"));
	m_Categories.AddString(_T("Equivalent Dose"));
	m_Categories.AddString(_T("Flow Rate"));
	m_Categories.AddString(_T("Force"));
	m_Categories.AddString(_T("Frequency"));
	m_Categories.AddString(_T("FuelEconomy"));
	m_Categories.AddString(_T("Illuminance"));
	m_Categories.AddString(_T("Inductance"));
	m_Categories.AddString(_T("Kinematic Viscosity"));
	m_Categories.AddString(_T("Mass"));
	m_Categories.AddString(_T("Power"));
	m_Categories.AddString(_T("Pressure"));
	m_Categories.AddString(_T("Resistance"));
	m_Categories.AddString(_T("SoundPower"));
	m_Categories.AddString(_T("Sound Pressure"));
	m_Categories.AddString(_T("Temperatures"));
	m_Categories.AddString(_T("Time Conversion"));
	m_Categories.AddString(_T("Torque"));
	m_Categories.AddString(_T("Velocity"));
	m_Categories.AddString(_T("Voltage"));
	m_Categories.AddString(_T("Volume"));

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CConversionsDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

void CConversionsDlg::TargetOptions()
{
	m_TargetUnit.ResetContent();

	const auto units = GetUnitsForCategory(category);
	for (LPCTSTR label : units)
	{
		m_TargetUnit.AddString(label);
	}

	if (m_TargetUnit.GetCount() > 0)
	{
		m_TargetUnit.SetCurSel(0);
	}
}

void CConversionsDlg::UnitOptions()
{
	m_SourceUnit.ResetContent();

	const auto units = GetUnitsForCategory(category);
	for (LPCTSTR label : units)
	{
		m_SourceUnit.AddString(label);
	}

	if (m_SourceUnit.GetCount() > 0)
	{
		m_SourceUnit.SetCurSel(0);
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CConversionsDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CConversionsDlg::OnCbnSelchangeComboCategory()
{
	int nIndex = m_Categories.GetCurSel();
	if (nIndex == CB_ERR)
	{
		return;
	}

	CString strSelected;
	m_Categories.GetLBText(nIndex, strSelected);

	category = static_cast<Category>(nIndex);

	UnitOptions();
	TargetOptions();
}

void CConversionsDlg::OnCbnSelchangeComboSourceUnit()
{
	TargetOptions();
}

using namespace nakaguma::math::conversions;

void CConversionsDlg::OnBnClickedButtonConvert()
{
	if (!UpdateData(TRUE))
	{
		return;
	}

	if (!_finite(mv_Value))
	{
		AfxMessageBox(_T("Please enter a valid numeric value."), MB_OK | MB_ICONWARNING);
		return;
	}

	const int catIndex = m_Categories.GetCurSel();
	const int srcIndex = m_SourceUnit.GetCurSel();
	const int dstIndex = m_TargetUnit.GetCurSel();

	if (catIndex == CB_ERR || srcIndex == CB_ERR || dstIndex == CB_ERR)
	{
		AfxMessageBox(_T("Please select a category, source unit, and target unit."), MB_OK | MB_ICONWARNING);
		return;
	}

	category = static_cast<Category>(catIndex);

	try
	{
		nakaguma::math::conversions::Results<double> res{};

		switch (category)
		{
		case Category::AbsorbedDose:
			res = nakaguma::math::conversions::Radiation<double>::Convert_Absorbed_Dose(
				mv_Value,
				static_cast<ABSORBED_DOSE_ENUM>(srcIndex),
				static_cast<ABSORBED_DOSE_ENUM>(dstIndex));
			break;

		case Category::Acceleration:
			res = Acceleration<double>::Convert(
				mv_Value,
				static_cast<ACCELERATION_ENUM>(srcIndex),
				static_cast<ACCELERATION_ENUM>(dstIndex));
			break;

		case Category::Activity:
			res = nakaguma::math::conversions::Radiation<double>::Convert_Activity(
				mv_Value,
				static_cast<ACTIVITY_ENUM>(srcIndex),
				static_cast<ACTIVITY_ENUM>(dstIndex));
			break;

		case Category::Angle:
			res = Angles<double>::Convert(
				mv_Value,
				static_cast<ANGLE_ENUM>(srcIndex),
				static_cast<ANGLE_ENUM>(dstIndex));
			break;

		case Category::Area:
			res = Areas<double>::Convert(
				mv_Value,
				static_cast<AREA_ENUM>(srcIndex),
				static_cast<AREA_ENUM>(dstIndex));
			break;

		case Category::Capacitance:
			res = nakaguma::math::conversions::Electrical_Components<double>::Convert_Capacitance(
				mv_Value,
				static_cast<CAPACITANCE_ENUM>(srcIndex),
				static_cast<CAPACITANCE_ENUM>(dstIndex));
			break;

		case Category::Density:
			res = Densities<double>::Convert(
				mv_Value,
				static_cast<DENSITY_ENUM>(srcIndex),
				static_cast<DENSITY_ENUM>(dstIndex));
			break;

		case Category::DigitalData:
			res = nakaguma::math::conversions::Digital_Data<double>::Convert(
				mv_Value,
				static_cast<DATA_SIZE_ENUM>(srcIndex),
				static_cast<DATA_SIZE_ENUM>(dstIndex));
			break;

		case Category::Distance:
			res = Distances<double>::Convert(
				mv_Value,
				static_cast<DISTANCE_ENUM>(srcIndex),
				static_cast<DISTANCE_ENUM>(dstIndex));
			break;

		case Category::DynamicViscosity:
			res = nakaguma::math::conversions::Viscosities<double>::Convert_Dynamic_Viscosity(
				mv_Value,
				static_cast<VISCOSITY_ENUM>(srcIndex),
				static_cast<VISCOSITY_ENUM>(dstIndex));
			break;

		case Category::ElectricalCharge:
			res = nakaguma::math::conversions::Electrical_Charge<double>::Convert(
				mv_Value,
				static_cast<CHARGE_ENUM>(srcIndex),
				static_cast<CHARGE_ENUM>(dstIndex));
			break;

		case Category::ElectricalCurrent:
			res = nakaguma::math::conversions::Electric_Current<double>::Convert(
				mv_Value,
				static_cast<CURRENT_ENUM>(srcIndex),
				static_cast<CURRENT_ENUM>(dstIndex));
			break;

		case Category::Energy:
			res = Energy<double>::Convert(
				mv_Value,
				static_cast<ENERGY_ENUM>(srcIndex),
				static_cast<ENERGY_ENUM>(dstIndex));
			break;

		case Category::EquivalentDose:
			res = nakaguma::math::conversions::Radiation<double>::Convert_Equivalent_Dose(
				mv_Value,
				static_cast<EQUIVALENT_DOSE_ENUM>(srcIndex),
				static_cast<EQUIVALENT_DOSE_ENUM>(dstIndex));
			break;

		case Category::FlowRate:
			res = Flow_Rate<double>::Convert(
				mv_Value,
				static_cast<FLOW_RATE_ENUM>(srcIndex),
				static_cast<FLOW_RATE_ENUM>(dstIndex));
			break;

		case Category::Force:
			res = Forces<double>::Convert(
				mv_Value,
				static_cast<FORCE_ENUM>(srcIndex),
				static_cast<FORCE_ENUM>(dstIndex));
			break;

		case Category::Frequency:
			res = Frequencies<double>::Convert(
				mv_Value,
				static_cast<FREQUENCY_ENUM>(srcIndex),
				static_cast<FREQUENCY_ENUM>(dstIndex));
			break;

		case Category::FuelEconomy:
			res = Fuel_Economy<double>::Convert(
				mv_Value,
				static_cast<FUEL_ECONOMY_ENUM>(srcIndex),
				static_cast<FUEL_ECONOMY_ENUM>(dstIndex));
			break;

		case Category::Illuminance:
			res = nakaguma::math::conversions::Illuminance<double>::Convert(
				mv_Value,
				static_cast<ILLUMINANCE_ENUM>(srcIndex),
				static_cast<ILLUMINANCE_ENUM>(dstIndex));
			break;

		case Category::Inductance:
			res = nakaguma::math::conversions::Electrical_Components<double>::Convert_Inductance(
				mv_Value,
				static_cast<INDUCTANCE_ENUM>(srcIndex),
				static_cast<INDUCTANCE_ENUM>(dstIndex));
			break;

		case Category::KinematicViscosity:
			res = nakaguma::math::conversions::Viscosities<double>::Convert_Kinematic_Viscosity(
				mv_Value,
				static_cast<VISCOSITY_ENUM>(srcIndex),
				static_cast<VISCOSITY_ENUM>(dstIndex));
			break;

		case Category::Mass:
			res = nakaguma::math::conversions::Masses<double>::Convert(
				mv_Value,
				static_cast<MASS_ENUM>(srcIndex),
				static_cast<MASS_ENUM>(dstIndex));
			break;

		case Category::Power:
			res = nakaguma::math::conversions::Power<double>::Convert(
				mv_Value,
				static_cast<POWER_ENUM>(srcIndex),
				static_cast<POWER_ENUM>(dstIndex));
			break;

		case Category::Pressure:
			res = nakaguma::math::conversions::Pressures<double>::Convert(
				mv_Value,
				static_cast<PRESSURE_ENUM>(srcIndex),
				static_cast<PRESSURE_ENUM>(dstIndex));
			break;

		case Category::Resistance:
			res = nakaguma::math::conversions::Electrical_Components<double>::Convert_Resistance(
				mv_Value,
				static_cast<RESISTANCE_ENUM>(srcIndex),
				static_cast<RESISTANCE_ENUM>(dstIndex));
			break;

		case Category::SoundPower:
			res = nakaguma::math::conversions::Sound_Acoustics<double>::Convert_Sound_Power(
				mv_Value,
				static_cast<SOUND_POWER_ENUM>(srcIndex),
				static_cast<SOUND_POWER_ENUM>(dstIndex));
			break;

		case Category::SoundPressure:
			res = nakaguma::math::conversions::Sound_Acoustics<double>::Convert_Sound_Pressure(
				mv_Value,
				static_cast<SOUND_PRESSURE_ENUM>(srcIndex),
				static_cast<SOUND_PRESSURE_ENUM>(dstIndex));
			break;

		case Category::Temperatures:
			res = nakaguma::math::conversions::Temperatures<double>::Convert(
				mv_Value,
				static_cast<TEMP_UNIT_ENUM>(srcIndex),
				static_cast<TEMP_UNIT_ENUM>(dstIndex));
			break;

		case Category::TimeConversion:
			res = nakaguma::math::conversions::Time_Conversions<double>::Convert(
				mv_Value,
				static_cast<TIME_CONVERSIONS_ENUM>(srcIndex),
				static_cast<TIME_CONVERSIONS_ENUM>(dstIndex));
			break;

		case Category::Torque:
			res = Torque<double>::Convert(
				mv_Value,
				static_cast<TORQUE_ENUM>(srcIndex),
				static_cast<TORQUE_ENUM>(dstIndex));
			break;

		case Category::Velocity:
			res = Velocities<double>::Convert(
				mv_Value,
				static_cast<VELOCITY_ENUM>(srcIndex),
				static_cast<VELOCITY_ENUM>(dstIndex));
			break;

		case Category::Voltage:
			res = nakaguma::math::conversions::Voltages<double>::Convert(
				mv_Value,
				static_cast<VOLTAGE_ENUM>(srcIndex),
				static_cast<VOLTAGE_ENUM>(dstIndex));
			break;

		case Category::Volume:
			res = Volumes<double>::Convert(
				mv_Value,
				static_cast<VOLUME_ENUM>(srcIndex),
				static_cast<VOLUME_ENUM>(dstIndex));
			break;

		default:
			AfxMessageBox(_T("Selected category is not implemented."), MB_OK | MB_ICONINFORMATION);
			return;
		}

		mv_Results = CString(res.get_result().c_str());
		UpdateData(FALSE);
	}
	catch (const std::exception& ex)
	{
		const CString errorMsg(ex.what());
		AfxMessageBox(errorMsg, MB_OK | MB_ICONERROR);
	}
}
