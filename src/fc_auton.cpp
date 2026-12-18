#include "fc_globls.h"
#include "main.h"

#define turnTime90 425

/*void auton_ramIntake( int ramCount = 3 )
{
	xfc::globals::g_pMatchload.set_value( 1 );
	xfc::globals::g_mgGantry.move( 127 );

	pros::delay( 500 );

	xfc::globals::g_mgLeft.move( 127 );
	xfc::globals::g_mgRight.move( 127 );
	pros::delay( 600 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	if ( ramCount > 1 )
	{
		for ( int i = 0; i < ( ramCount - 1 ); ++i )
		{
			pros::delay( 50 );

			xfc::globals::g_mgLeft.move( -64 );
			xfc::globals::g_mgRight.move( -64 );
			pros::delay( 125 );
			xfc::globals::g_mgLeft.brake();
			xfc::globals::g_mgRight.brake();

			pros::delay( 50 );

			xfc::globals::g_mgLeft.move( 127 );
			xfc::globals::g_mgRight.move( 127 );
			pros::delay( 300 );
			xfc::globals::g_mgLeft.brake();
			xfc::globals::g_mgRight.brake();
		}
	}

	pros::delay( 250 );
	
	xfc::globals::g_mgGantry.brake();
	xfc::globals::g_pMatchload.set_value( 0 );
}*/

void auton_toggle()
{
	xfc::globals::g_mgGantry.move( 127 );
	while( static_cast<double>( xfc::globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) > 55 ) pros::delay( 20 );
	xfc::globals::g_mgGantry.move( -127 );
	while( static_cast<double>( xfc::globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) < 85 ) pros::delay( 20 );

	for( int idx = 1; idx < 2; ++idx )
	{
		xfc::globals::g_cChassis.arcade( -127, 0 );
		pros::delay( 500 );
		xfc::globals::g_cChassis.arcade( 0, 0 );

		xfc::globals::g_mgGantry.move( 127 );
		while( static_cast<double>( xfc::globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) > 55 ) pros::delay( 20 );
		xfc::globals::g_mgGantry.move( -127 );
		while( static_cast<double>( xfc::globals::g_eGantryMonitor.get_angle() ) / static_cast<double>( 100 ) < 85 ) pros::delay( 20 );
	}
}

/// @brief Dummy auton
void auton_dummy()
{
	pros::delay( 250 );
}

/// @brief Skills auton
void auton_skills()
{
	xfc::globals::g_cChassis.moveToPose( xfc::globals::g_cChassis.getPose().x, 68.5, 0, 1500, {}, false );
	pros::delay( 250 );
	xfc::globals::g_cChassis.turnToHeading( -41.4, 1500, {}, false );

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( 127 );
	pros::delay( 500 );
	xfc::globals::g_mgGantry.brake();

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( 64 );
	xfc::globals::g_mgRight.move( 64 );
	pros::delay( 1000 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( -64 );
	pros::delay( 800 );
	xfc::globals::g_mgGantry.brake();
	xfc::globals::g_pClaw.set_value( false );

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( -64 );
	xfc::globals::g_mgRight.move( -64 );
	pros::delay( 200 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();
}

// goto y: 18.6
// turn theta to 90
// raise claw
// goto x: 18.0
// lower claw & release
// backup to x: -5
// turn theta to 180
// drive forwards for 1 second
// backup for 0.5 seconds
// drive forwards for 1 second

/// @brief Left side auton
void auton_left()
{
	xfc::globals::g_cChassis.moveToPose( xfc::globals::g_cChassis.getPose().x, 19.5, 0, 1500, { .forwards = true }, false );
	pros::delay( 250 );
	xfc::globals::g_cChassis.turnToHeading( 90, 1500, {}, false );

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( 127 );
	pros::delay( 300 );
	xfc::globals::g_mgGantry.brake();

	pros::delay( 250 );

	xfc::globals::g_cChassis.moveToPose( 24.5, xfc::globals::g_cChassis.getPose().y, 90, 1500, { .forwards = true }, false );

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( -127 );
	pros::delay( 500 );
	xfc::globals::g_mgGantry.brake();
	xfc::globals::g_pClaw.set_value( false );

	pros::delay( 250 );

	xfc::globals::g_cChassis.moveToPose( 0, xfc::globals::g_cChassis.getPose().y, 90, 1500, { .forwards = false }, false );
	pros::delay( 250 );
	xfc::globals::g_cChassis.turnToHeading( 180, 1500, {}, false );

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( 127 );
	xfc::globals::g_mgRight.move( 127 );
	pros::delay( 1000 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( -64 );
	xfc::globals::g_mgRight.move( -64 );
	pros::delay( 500 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( 127 );
	xfc::globals::g_mgRight.move( 127 );
	pros::delay( 500 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();
}

/// @brief Right side auton
void auton_right()
{
	xfc::globals::g_cChassis.moveToPose( xfc::globals::g_cChassis.getPose().x, 19.5, 0, 1500, { .forwards = true }, false );
	pros::delay( 250 );
	xfc::globals::g_cChassis.turnToHeading( -90, 1500, {}, false );

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( 127 );
	pros::delay( 300 );
	xfc::globals::g_mgGantry.brake();

	pros::delay( 250 );

	xfc::globals::g_cChassis.moveToPose( -24.5, xfc::globals::g_cChassis.getPose().y, -90, 1500, { .forwards = true }, false );

	pros::delay( 250 );

	xfc::globals::g_mgGantry.move( -127 );
	pros::delay( 500 );
	xfc::globals::g_mgGantry.brake();
	xfc::globals::g_pClaw.set_value( false );

	pros::delay( 250 );

	xfc::globals::g_cChassis.moveToPose( 0, xfc::globals::g_cChassis.getPose().y, -90, 1500, { .forwards = false }, false );
	pros::delay( 250 );
	xfc::globals::g_cChassis.turnToHeading( -180, 1500, {}, false );

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( 127 );
	xfc::globals::g_mgRight.move( 127 );
	pros::delay( 1000 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( -64 );
	xfc::globals::g_mgRight.move( -64 );
	pros::delay( 500 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();

	pros::delay( 250 );

	xfc::globals::g_mgLeft.move( 127 );
	xfc::globals::g_mgRight.move( 127 );
	pros::delay( 500 );
	xfc::globals::g_mgLeft.brake();
	xfc::globals::g_mgRight.brake();
}

/// @brief Centre auton
void auton_centre()
{
	xfc::globals::g_pClaw.set_value( 1 );

	xfc::globals::g_cChassis.arcade( -127, 0 );
	pros::delay( 750 );
	xfc::globals::g_cChassis.arcade( 0, 0 );

	auton_toggle();
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *0
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous()
{
	if ( xfc::globals::g_iGameState != xfc::E_GAMESTATE_AUTON )
	{
		xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "NEW STATE: AUTON" );
		xfc::globals::g_iGameState = xfc::E_GAMESTATE_AUTON;
	}

	xfc::globals::g_bAutonHasOccured = true;

	switch ( xfc::globals::g_iAuton )
	{
		case xfc::E_AUTON_NULL:
		default:
			auton_dummy();
			break;
		
		case xfc::E_AUTON_SKILLS:
			auton_skills();
			break;
		
		case xfc::E_AUTON_LEFT:
			auton_left();
			break;
		
		case xfc::E_AUTON_RIGHT:
			auton_right();
			break;
		
		case xfc::E_AUTON_CENTRE:
			auton_centre();
			break;
	}

	xfc::globals::g_cChassis.arcade( 0, 0 );
	xfc::globals::g_mgGantry.brake();

#ifndef XFC_FORCE_AUTON_ALWAYS
	// Auton program has finished -- now we wait
	while ( true ) { pros::delay( 20 ); }
#endif
}