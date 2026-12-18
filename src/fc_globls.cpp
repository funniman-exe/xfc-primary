//#include "__use_lemlib.h"

#include "pros.h"
#include "pros/optical.hpp"
#include "fc_globls.h"

#define HORIZ_DRIFT 2

namespace xfc
{
    namespace globals
    {
        int8_t g_iGameState = E_GAMESTATE_NULL;
		int8_t g_iAlliance = E_ALLIANCE_NULL;
        uint16_t g_iAuton = E_AUTON_NULL;

        // UI Stuff
        lv_obj_t *g_tTabber = nullptr;
        lv_obj_t *g_tTabBtns = nullptr;

        lv_obj_t *g_tTabMain = nullptr;
        lv_obj_t *g_tTabCon = nullptr;

		double g_dImuPitchError = 0;
		double g_dImuYawError = 0;
		double g_dImuRollError = 0;

		double g_dImuCorrectedPitch = 0;
		double g_dImuCorrectedYaw = 0;
		double g_dImuCorrectedRoll = 0;

        // Match config options
        bool g_bAutonHasOccured = false;
        bool g_bIsCompetitionMatch = false;

        // Controllers
        pros::Controller *g_cMaster = nullptr;
        pros::Controller *g_cSlave = nullptr;

        // Motors -- negitive numbers denote reversed motors
        pros::MotorGroup g_mgLeft( { MGLeft1Port, MGLeft2Port, MGLeft3Port }, pros::MotorGearset::blue );
        pros::MotorGroup g_mgRight( { MGRight1Port, MGRight2Port, MGRight3Port }, pros::MotorGearset::blue );

        pros::MotorGroup g_mgGantry( { MGGantry1Port, MGGantry2Port }, pros::MotorGearset::green );

        pros::Rotation g_eGantryMonitor( GantryTrackingPort );

        pros::adi::Pneumatics g_pClaw( ClawPneumaticsPort, false );

#ifdef CLAW_USE_TILT
        pros::adi::Pneumatics g_pClawTilt( ClawTiltPneumaticsPort, false );
#endif

		pros::Optical g_oToggleColSensor( ToggleColourSensorPort );
        pros::Distance g_dClawDistSensor( ClawDistanceSensorPort );

#ifdef __XFC_USE_LEMLIB
        // LemLib Stuff
        lemlib::Drivetrain g_dDrivetrain( &g_mgLeft, &g_mgRight, 12.25, lemlib::Omniwheel::NEW_325, 360, HORIZ_DRIFT );

        pros::Imu g_iImu( IMUPort );
        // pros::Rotation g_eHoriz( HorizTrackingPort );
        pros::Rotation g_eVert( VertTrackingPort );

        lemlib::TrackingWheel g_tVertTrackingWheel( &g_eVert, lemlib::Omniwheel::NEW_275, -0.10 );

        lemlib::OdomSensors g_sSensors( &g_tVertTrackingWheel, nullptr, nullptr, nullptr, &g_iImu );

        lemlib::ControllerSettings g_pidConLateral( 10, // proportional gain (kP)
                                                    0, // integral gain (kI)
                                                    3, // derivative gain (kD)
                                                    3, // anti windup
                                                    1, // small error range, in inches
                                                    100, // small error range timeout, in milliseconds
                                                    3, // large error range, in inches
                                                    500, // large error range timeout, in milliseconds
                                                    20 // maximum acceleration (slew)
        );

        lemlib::ControllerSettings g_pidConAngular( 2, // proportional gain (kP)
                                                    0, // integral gain (kI)
                                                    10, // derivative gain (kD)
                                                    3, // anti windup
                                                    1, // small error range, in degrees
                                                    100, // small error range timeout, in milliseconds
                                                    3, // large error range, in degrees
                                                    500, // large error range timeout, in milliseconds
                                                    0 // maximum acceleration (slew)
        );

        lemlib::Chassis g_cChassis( g_dDrivetrain, g_pidConLateral, g_pidConAngular, g_sSensors );
#endif
    }
}