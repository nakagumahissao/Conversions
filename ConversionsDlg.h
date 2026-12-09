
// ConversionsDlg.h : header file
//

#pragma once

enum class Category
{
	AbsorbedDose = 0,
	Acceleration,
	Activity,
	Angle,
	Area,
	Capacitance,
	Density,
	DigitalData,
	Distance,
	DynamicViscosity,
	ElectricalCharge,
	ElectricalCurrent,
	Energy,
	EquivalentDose,
	FlowRate,
	Force,
	Frequency,
	FuelEconomy,
	Illuminance,
	Inductance,
	KinematicViscosity,
	Mass,
	Power,
	Pressure,
	Resistance,
	SoundPower,
	SoundPressure,
	Temperatures,
	TimeConversion,
	Torque,
	Velocity,
	Voltage,
	Volume
};

// CConversionsDlg dialog
class CConversionsDlg : public CDialogEx
{
// Construction
public:
	CConversionsDlg(CWnd* pParent = nullptr);	// standard constructor

	void UnitOptions();
	void TargetOptions();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONVERSIONS_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
protected:
	CComboBox m_SourceUnit;
    CComboBox m_Categories;
	CComboBox m_TargetUnit;
	Category category;
public:
    afx_msg void OnCbnSelchangeComboCategory();
    afx_msg void OnCbnSelchangeComboSourceUnit();
protected:
    double mv_Value;
public:
    afx_msg void OnBnClickedButtonConvert();
    CString mv_Results;
};
