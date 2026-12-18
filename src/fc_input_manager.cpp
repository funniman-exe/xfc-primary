#include "fc_input_manager.h"
#include "fc_globls.h"
#include "main.h"
#include "pros/motors.h"
#include "pros/optical.h"
#include "pros/rtos.hpp"
#include <cstdint>

namespace xfc
{
	int32_t prevDir = 0;
	int32_t prevTurn = 0;

	bool prevClaw = false;	// prev matchload status
	bool clawStatus = false; // current matchload status
	int32_t prevClawDist = 999; // prev distance from claw to pin
	int32_t realPrevClawDist = 999;

	bool prevClawTilt = false;	// prev matchload status
	bool clawTiltStatus = false; // current matchload status

	bool parkingPressed = false; // are both parking switches pressed?

	// bool autoparkEnabled = false; // is autopark enabled?

	void fc_awaitAutopark()
	{
		// auton only happens in full matches and auton skills, not driver skills
		if ( xfc::globals::g_bAutonHasOccured )
			pros::delay( 98000 ); // 98 Seconds (total match not including auton is 105 seconds)
		else
			pros::delay( 53000 ); // 53 Seconds (total match is 60 seconds)
		
		// parking does not exist in vex override
		// autoparkEnabled = true;

		while ( globals::g_iGameState != E_GAMESTATE_DISABLED )
		{
			globals::g_cMaster->rumble( "-" );
			pros::delay( 250 );
		}
	}

	/// @brief INTERNAL
	void fc_updateArcade()
	{
		// Arcade control scheme
		int32_t dir = globals::g_cMaster->get_analog( ANALOG_LEFT_Y );		// Gets amount forward/backward from left joystick
		int32_t turn = globals::g_cMaster->get_analog( ANALOG_RIGHT_X );	// Gets the turn left/right from right joystick

		if ( ( dir != prevDir ) || ( turn != prevTurn ) )
		{
#ifndef __XFC_USE_LEMLIB
			globals::g_mgLeft.move( dir + ( turn / 1.5 ) );					// Sets left motor voltage
			globals::g_mgRight.move( dir - ( turn / 1.5 ) );				// Sets right motor voltage
#else
			globals::g_cChassis.arcade( dir, turn );						// Arcade controls
#endif

			prevDir = dir;
			prevTurn = turn;
		}
	}

	#define targetGantryVoltage 127
	#define targetGantrySoftVoltage 87

	#define targetGantryVoltageDown 127
	#define targetGantrySoftVoltageDown 87

	#define gantryLowestDegrees 88
	#define gantrySoftLowestDegrees 92
	#define gantryHighestDegrees 0
	#define gantrySoftHighestDegrees 0

	bool L2LastHit = false;

	/// @brief Formula to slow motor speed near the limit of the motor range
	/// @param maxVoltage [uint8_t] minimum allowable voltage to pass to motors (clamped to a range from 0 to 127)
	/// @param minVoltage [uint8_t] maximum allowable voltage to pass to motors (clamped to a range from 0 to 127)
	/// @param limitInitial [double] degrees of encoder to begin enforcing speed decrease
	/// @param limitFinal [double] degrees of encoder defining the absolute limit of the motor position
	/// @return adjusted motor voltage (clamped to a range from minVoltage to maxVoltage)
	double fc_gantryLimitFormula( uint8_t maxVoltage, uint8_t minVoltage, double limitInitial, double limitFinal )
	{
		// clamp voltages
		maxVoltage = std::max( static_cast<uint8_t>( 0 ), std::min( static_cast<uint8_t>( 127 ), maxVoltage ) );
		minVoltage = std::max( static_cast<uint8_t>( 0 ), std::min( static_cast<uint8_t>( 127 ), minVoltage ) );

		// angle returned by get_angle() is represented in centidegrees, we must convert it to standard degrees
		double angle = static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 );

		// the actual formula
		double result = ( limitFinal - angle ) / ( limitFinal - limitInitial );

		// converting the formula to voltage, and clamping the result
		return std::max( static_cast<double>( minVoltage ), static_cast<double>( maxVoltage ) * std::min( static_cast<double>( 1 ), result ) );
	}
	
	// #define GANTRY_POSITION_STEPPING
	// #define GANTRY_USE_MOTOR_LIMITING
	#define GANTRY_USE_ANIT_TIP

	/// @brief INTERNAL
	void fc_updateGantry()
	{
#ifdef GANTRY_USE_ANIT_TIP
		bool isTipping1 = ( globals::g_dImuCorrectedRoll <= -7.5 || globals::g_dImuCorrectedRoll >= 7.5 );
		bool isTipping2 = ( globals::g_dImuCorrectedPitch <= -7.5 || globals::g_dImuCorrectedPitch >= 7.5 );

		bool isTipping = ( isTipping1 || isTipping2 );

		std::cout << "tipping: " << isTipping << std::endl;
		
		bool ignoreTip = ( globals::g_dImuCorrectedRoll <= -30 || globals::g_dImuCorrectedRoll >= 30 );
		ignoreTip &= ( globals::g_dImuCorrectedPitch <= -30 || globals::g_dImuCorrectedPitch >= 30 );

		std::cout << "ignore tip: " << ignoreTip << std::endl;

		isTipping &= !ignoreTip;

		std::cout << "new tipping: " << isTipping << std::endl;
#else
		bool isTipping = false;
		bool ignoreTip = true;
#endif

		if ( !isTipping || globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L1 ) )
		{

#ifdef GANTRY_POSITION_STEPPING
			static int8_t lastMoveDir = 0;
			static double lastMovingAngle = 0;
#endif

			if ( !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R1 )
				&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R2 )
				&& !L2LastHit )
			{
#ifdef GANTRY_POSITION_STEPPING
				if ( lastMovingAngle == 0 )
					lastMovingAngle = static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 );

				double angle = static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 );

				if ( lastMoveDir > 0 )
				{
					if ( angle > 0 && lastMoveDir < 0 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle >= 19.4 && lastMoveDir <= 19.4 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle >= 33.75 && lastMoveDir <= 33.75 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle >= 48.4 && lastMoveDir <= 48.4 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle >= 60.8 && lastMoveDir <= 60.8 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle >= 73.2 && lastMoveDir <= 73.2 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
				}
				else if ( lastMoveDir < 0 )
				{
					if ( angle < 73.2 && lastMoveDir > 73.2 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle <= 60.8 && lastMoveDir >= 60.8 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle <= 48.4 && lastMoveDir >= 48.4 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle <= 33.75 && lastMoveDir >= 33.75 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle <= 19.4 && lastMoveDir >= 19.4 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
					else if ( angle <= 0 && lastMoveDir >= 0 )
					{
						globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
						globals::g_mgGantry.brake();
					}
				}
#else
				globals::g_mgGantry.brake();
#endif
			}

			if ( globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R1 )
				&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R2 )
				&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) )
			{
#ifdef GANTRY_POSITION_STEPPING
				lastMoveDir = 1;
				lastMovingAngle = 0;
#endif

//				if ( ( static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) ) < 80 )
//				{
					// globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
#ifdef GANTRY_USE_MOTOR_LIMITING
					globals::g_mgGantry.move( fc_gantryLimitFormula( targetGantryVoltage, 0, 36, gantryHighestDegrees ) );
#else
					globals::g_mgGantry.move( targetGantryVoltage );
#endif
//				}
//				else
//				{
//					globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_COAST );
//					globals::g_mgGantry.brake();
//				}
			}

			if ( !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R1 )
				&& globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R2 )
				&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) )
			{
#ifdef GANTRY_POSITION_STEPPING
				lastMoveDir = -1;
				lastMovingAngle = 0;
#endif

//				if ( ( static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) ) < 32 )
//				{
					// globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );
#ifdef GANTRY_USE_MOTOR_LIMITING
					globals::g_mgGantry.move( 0 - ( fc_gantryLimitFormula( targetGantryVoltageDown, 0, 45, gantryLowestDegrees ) ) );
#else
					globals::g_mgGantry.move( -targetGantryVoltageDown );
#endif
//				}
//				else
//				{
//					globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_COAST );
//					globals::g_mgGantry.brake();
//				}
			}

#ifdef GANTRY_USE_MOTOR_LIMITING
			if ( !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R1 )
				&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_R2 )
				&& ( globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) || L2LastHit ) )
			{
#ifdef GANTRY_POSITION_STEPPING
				lastMoveDir = -1;
				lastMovingAngle = 0;
#endif

				L2LastHit = true;

				if ( ( static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) ) < 80 )
				{
					// globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_HOLD );

					globals::g_mgGantry.move( 0 - ( fc_gantryLimitFormula( targetGantrySoftVoltageDown, 0, 45, gantrySoftLowestDegrees ) ) );
				}
				else if ( ( static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) ) < 87.6 )
				{
					globals::g_mgGantry.move( -48 );
				}
				else
				{
					globals::g_mgGantry.brake();
					L2LastHit = false;
				}
			}
#endif
		}
		else
		{
			// Anti-tip
#ifdef GANTRY_USE_MOTOR_LIMITING
			globals::g_mgGantry.move( 0 - ( fc_gantryLimitFormula( targetGantryVoltageDown, 0, 45, gantryLowestDegrees ) ) );
#else
			globals::g_mgGantry.move( -targetGantryVoltageDown );
#endif
		}

//		std::cout << fc_gantryLimitFormula( targetGantryVoltage, 0, 40, gantryHighestDegrees ) << std::endl;
	}

#if 0
	double redStart = 0;
	double redEnd = 20;

	double yellowStart = 35;
	double yellowEnd = 65;

	double blueStart = 90;
	double blueEnd = 230;

	/// @brief INTERNAL
	void fc_updateOptical()
	{
		return;

		double hue = globals::g_oToggleColSensor.get_hue();

		
	}
#endif

	/// @brief INTERNAL
	void fc_updateOutput()
	{
		/*
		if ( !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L1 )
			&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) )
		{
			globals::g_mClawTilt.set_brake_mode( MOTOR_BRAKE_HOLD );
			globals::g_mClawTilt.brake();
		}

		if ( globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L1 )
			&& !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) )
		{
			globals::g_mClawTilt.move( 127 );
		}

		if ( !globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L1 )
			&& globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_L2 ) )
		{
			globals::g_mClawTilt.move( -127 );
		}
		*/
	}

	/// @brief INTERNAL
	void fc_updateSolenoids()
	{
		bool setUseDist = false;

		// Claw
		if ( fc_checkSmartDeviceInstalled( ClawDistanceSensorPort ) )
		{
			double distTrigger = 55 + ( 20 * globals::g_iImu.get_accel().x );
			double distReset = distTrigger + 10 + ( 8 * globals::g_iImu.get_accel().x );

			if ( globals::g_dClawDistSensor.get() <= distTrigger )
			{
				if ( prevClawDist > distReset )
				{
					globals::g_pClaw.set_value( true );
					clawStatus = true;
					prevClaw = true;
					setUseDist = true;
					prevClawDist = globals::g_dClawDistSensor.get();
				}
			}
			
			if ( globals::g_dClawDistSensor.get() > distReset )
			{
				prevClawDist = globals::g_dClawDistSensor.get();
			}
		}

		if ( !setUseDist )
		{
			bool currClaw = globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_A );

			if ( currClaw != prevClaw )
			{
				if ( currClaw )
				{
					clawStatus = !clawStatus;
					globals::g_pClaw.set_value( clawStatus );
				}

				prevClaw = currClaw;
			}
		}

#if CLAW_USE_TILT
		// Tilt
		bool currClawTilt = globals::g_cMaster->get_digital( pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_B );

		if ( currClawTilt != prevClawTilt )
		{
			if ( currClawTilt )
			{
				clawTiltStatus = !clawTiltStatus;
				globals::g_pClawTilt.set_value( clawTiltStatus );
			}

			prevClawTilt = currClawTilt;
		}
#endif
	}

	/// @brief Controller update routine
	void fc_updateControls()
	{
		fc_updateArcade();
		fc_updateGantry();
		// fc_updateOptical();
		fc_updateOutput();
		fc_updateSolenoids();
	}

	/// @brief Constantly corrects imu pitch yaw and roll values in case they have an ambient drift
	void fc_imuCorrectionLoop()
	{
		while ( true )
		{
			if ( globals::g_iGameState == xfc::E_GAMESTATE_DRIVER )
			{
				globals::g_dImuCorrectedPitch = globals::g_iImu.get_pitch() - globals::g_dImuPitchError;
				globals::g_dImuCorrectedYaw = globals::g_iImu.get_yaw() - globals::g_dImuYawError;
				globals::g_dImuCorrectedRoll = globals::g_iImu.get_roll() - globals::g_dImuRollError;
			}

			pros::delay( 20 );
		}
	}

	/// @brief Input Manager Initialization
	void fc_initInput()
	{
		fc_log( logTypes::Debug, false, true, __func__, "Input subsystem started initializing\n" );
		
		//globals::g_pMatchload.set_value( 0 );
		//globals::g_pDeload.set_value( 0 );
		//globals::g_pParking.set_value( 0 );

		globals::g_pClaw.set_value( 0 );

#ifdef CLAW_USE_TILT
		globals::g_pClawTilt.set_value( 0 );
#endif

		globals::g_mgGantry.set_brake_mode( pros::E_MOTOR_BRAKE_COAST );

		while( static_cast<double>( globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) < 85 )
		{
			globals::g_mgGantry.move( 0 - ( fc_gantryLimitFormula( targetGantrySoftVoltageDown, 0, 55, gantryLowestDegrees ) ) );
		}

		globals::g_mgGantry.brake();

		globals::g_cMaster = new pros::Controller( pros::E_CONTROLLER_MASTER );
		globals::g_cSlave = new pros::Controller( pros::E_CONTROLLER_PARTNER );

		globals::g_cMaster->clear();
        globals::g_cSlave->clear();

		// on startup, automatically clamp
		xfc::globals::g_pClaw.set_value( true );
		xfc::clawStatus = true;
		xfc::prevClaw = true;
		xfc::prevClawDist = xfc::globals::g_dClawDistSensor.get();

		fc_log( logTypes::Debug, false, true, __func__, "Input subsystem finished initializing\n" );
	}

	/// @brief Input Manager Destructor
	void fc_deinitInput()
	{
		delete globals::g_cMaster;
		delete globals::g_cSlave;

		globals::g_cMaster = nullptr;
		globals::g_cSlave = nullptr;
	}

	bool fc_checkSmartDeviceInstalled( int16_t port )
	{
		if ( port < 0 )
			port = 0 - port;

		pros::DeviceType tempType = pros::Device::get_plugged_type( port );

		if ( tempType == pros::DeviceType::undefined )
			fc_log( logTypes::Warning, false, true, __func__, "pros::Device::get_plugged_type( %i ) returned undefined (%i)!\n", port, pros::DeviceType::undefined );

		return ( tempType != pros::DeviceType::none );
	}
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol()
{
	xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "We are in opcontrol" );

#ifdef XFC_FORCE_AUTON_ALWAYS
	pros::delay( 4000 );
	autonomous();

	xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "We are in opcontrol (2)" );
#endif

	if ( xfc::globals::g_iGameState != xfc::E_GAMESTATE_DRIVER )
	{
		xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "NEW STATE: DRIVER" );
		xfc::globals::g_iGameState = xfc::E_GAMESTATE_DRIVER;
	}

	if ( xfc::globals::g_bIsCompetitionMatch ) pros::Task autopark( xfc::fc_awaitAutopark );

	while ( true )
	{
		if ( xfc::globals::g_cMaster->is_connected() )
			xfc::fc_updateControls();

		pros::delay( 20 );
	}
}