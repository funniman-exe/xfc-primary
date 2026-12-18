#pragma once

#include "__use_lemlib.h"
#include "main.h"

#define libname "XFC [PROS]"
#define shortlibname "XFC"
#define botname "Anita Job"
#define gamename "Override"

#define scr_width 480
#define scr_height 240
#define scr_height_full ( scr_height + 32 )

#define MGLeft1Port 1
#define MGLeft2Port 2
#define MGLeft3Port -3

#define MGRight1Port -11
#define MGRight2Port -12
#define MGRight3Port 13

#define MGGantry1Port -9
#define MGGantry2Port 10

#define GantryTrackingPort 6

#define ClawPneumaticsPort 'a'
#define ClawTiltPneumaticsPort 'c'

#define ToggleColourSensorPort 15
#define ClawDistanceSensorPort 4

#define IMUPort 19

#define VertTrackingPort 20

// #define CLAW_USE_TILT

namespace xfc
{
    enum GAMESTATE
    {
        E_GAMESTATE_NULL = -1,
        E_GAMESTATE_DISABLED,
        E_GAMESTATE_INIT,
        E_GAMESTATE_SHUTDOWN,
        E_GAMESTATE_COMPINIT,
        E_GAMESTATE_AUTON,
        E_GAMESTATE_DRIVER,
		E_GAMESTATE_SIZE
    };

	enum ALLIANCE
	{
		E_ALLIANCE_NULL = -1,
		E_ALLIANCE_BLUE,
		E_ALLIANCE_RED,
		E_ALLIANCE_SIZE
	};

    enum AUTON
    {
        E_AUTON_NULL,
        E_AUTON_SKILLS,
        E_AUTON_LEFT,
        E_AUTON_RIGHT,
        E_AUTON_CENTRE
    };

    inline const char* g_sValidAutons =
        "Null\n"
        "Skills\n"
        "Left\n"
        "Right\n"
        "Centre\n";

    namespace globals
    {
        extern int8_t g_iGameState; // Gamestate (use GAMESTATE enum)
		extern int8_t g_iAlliance; // Alliance (use ALLIANCE enum)
        extern uint16_t g_iAuton; // Auton (use AUTON enum)

        // UI Stuff
        extern lv_obj_t *g_tTabber; // LVGL Tabber
        extern lv_obj_t *g_tTabBtns; // LVGL Tabber (Buttons)

        extern lv_obj_t *g_tTabMain; // LVGL Main Tab
        extern lv_obj_t *g_tTabCon; // LVGL Console Tab

		extern double g_dImuPitchError;
		extern double g_dImuYawError;
		extern double g_dImuRollError;

		extern double g_dImuCorrectedPitch;
		extern double g_dImuCorrectedYaw;
		extern double g_dImuCorrectedRoll;

        // Match config options
        extern bool g_bAutonHasOccured;
        extern bool g_bIsCompetitionMatch;

        // Controllers
        extern pros::Controller *g_cMaster; // Master Controller
        extern pros::Controller *g_cSlave; // Slave Controller (no use as of yet)

        // Motors
        extern pros::MotorGroup g_mgLeft; // Drivetrain Left Motorgroup
        extern pros::MotorGroup g_mgRight; // Drivetrain Right Motorgroup

        extern pros::MotorGroup g_mgGantry; // Pin Gantry Motorgroup

        extern pros::Rotation g_eGantryMonitor; // Pin Gantry Rotation Sensor

        extern pros::adi::Pneumatics g_pClaw;

#ifdef CLAW_USE_TILT
        extern pros::adi::Pneumatics g_pClawTilt;
#endif

		extern pros::Optical g_oToggleColSensor;
        extern pros::Distance g_dClawDistSensor;

#ifdef __XFC_USE_LEMLIB
        // LemLib Stuff
        extern lemlib::Drivetrain g_dDrivetrain; // Drivetrain

        extern pros::Imu g_iImu; // PID IMU 
        // extern pros::Rotation g_eHoriz; // PID Horizontal Rotation Sensor
        extern pros::Rotation g_eVert; // PID Vertical Rotation Sensor

        // extern lemlib::TrackingWheel g_tHorizTrackingWheel; // PID Horizontal Tracking Wheel
        extern lemlib::TrackingWheel g_tVertTrackingWheel; // PID Vertical Tracking Wheel

        extern lemlib::OdomSensors g_sSensors; // PID Odom Sensors

        extern lemlib::ControllerSettings g_pidConLateral; // PID Controller (Lateral)
        extern lemlib::ControllerSettings g_pidConAngular; // PID Controller (Angular)

        extern lemlib::Chassis g_cChassis; // Chassis
#endif
    }
}