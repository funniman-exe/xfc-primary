#include "fc_globls.h"
#include "fc_log.h"
#include "liblvgl/core/lv_obj.h"
#include "liblvgl/core/lv_obj_pos.h"
#include "liblvgl/widgets/lv_label.h"
#include "main.h"
#include "fc_main_screen.h"

#define TABBER_VISIBLE_ON_START

LV_IMG_DECLARE( SCARY );

namespace xfc
{
	static void fc_allianceSwitcher_callback( lv_event_t* event )
	{
		lv_event_code_t evCode = lv_event_get_code( event );

		if ( evCode == LV_EVENT_VALUE_CHANGED )
		{
			if ( globals::g_iAlliance == E_ALLIANCE_BLUE )
			{
				globals::g_iAlliance = E_ALLIANCE_RED;
				lv_label_set_text( globals::g_allianceSwitchLabel, "Red" );
				fc_log( Info, false, false, __func__, "Updated alliance selection to RED\n" );
			}
			else if ( globals::g_iAlliance == E_ALLIANCE_RED )
			{
				globals::g_iAlliance = E_ALLIANCE_BLUE;
				lv_label_set_text( globals::g_allianceSwitchLabel, "Blue" );
				fc_log( Info, false, false, __func__, "Updated alliance selection to BLUE\n" );
			}
		}
	}

	static void fc_autonSwithcer_callback( lv_event_t* event )
	{
		lv_event_code_t evCode = lv_event_get_code( event );

		if ( evCode == LV_EVENT_VALUE_CHANGED )
		{
			globals::g_iAuton = lv_dropdown_get_selected( globals::g_autonDropdown );
			fc_log( Info, false, false, __func__, "Chose new auto configuration: %i\n", globals::g_iAuton );
		}
	}

	static void fc_toggleCount_callback( lv_event_t* event )
	{
		lv_event_code_t evCode = lv_event_get_code( event );

		if ( evCode == LV_EVENT_VALUE_CHANGED )
		{
			globals::g_iToggleCount = lv_dropdown_get_selected( globals::g_toggleCountDropdown );
			fc_log( Info, false, false, __func__, "Chose new toggle count: %i\n", globals::g_iToggleCount );
		}
	}

	void fc_vis_setupMain()
	{
		lv_obj_t *iTabMain_CentrePiece = lv_img_create( globals::g_tTabMain );
		lv_img_set_src( iTabMain_CentrePiece, &SCARY );
		lv_obj_set_pos( iTabMain_CentrePiece , scr_width / 2 , scr_height / 2 );

		globals::g_xPosLabel = lv_label_create( globals::g_tTabMain );
		globals::g_yPosLabel = lv_label_create( globals::g_tTabMain );
		globals::g_thetaLabel = lv_label_create( globals::g_tTabMain );

		lv_label_set_recolor( globals::g_xPosLabel, true );
		lv_label_set_recolor( globals::g_yPosLabel, true );
		lv_label_set_recolor( globals::g_thetaLabel, true );

		lv_obj_set_size( globals::g_xPosLabel, lv_pct( 300 ), lv_pct( 300 ) );
		lv_obj_set_size( globals::g_yPosLabel, lv_pct( 300 ), lv_pct( 300 ) );
		lv_obj_set_size( globals::g_thetaLabel, lv_pct( 300 ), lv_pct( 300 ) );

		lv_obj_set_pos( globals::g_xPosLabel, 0, 0 );
		lv_obj_set_pos( globals::g_yPosLabel, 0, 20 );
		lv_obj_set_pos( globals::g_thetaLabel, 0, 40 );

		globals::g_iAlliance = E_ALLIANCE_BLUE;

		globals::g_allianceSwitchBtn = lv_btn_create( globals::g_tTabMain );
		lv_obj_add_event_cb( globals::g_allianceSwitchBtn, fc_allianceSwitcher_callback, LV_EVENT_ALL, nullptr );
		lv_obj_add_flag( globals::g_allianceSwitchBtn, LV_OBJ_FLAG_CHECKABLE );
		lv_obj_add_flag( globals::g_allianceSwitchBtn, LV_OBJ_FLAG_HIDDEN );
		lv_obj_set_size( globals::g_allianceSwitchBtn, 80, 50 );
		lv_obj_set_pos( globals::g_allianceSwitchBtn, 130, 0 );

		globals::g_allianceSwitchLabel = lv_label_create( globals::g_allianceSwitchBtn );
		lv_label_set_text( globals::g_allianceSwitchLabel, "Blue" );
		lv_obj_center( globals::g_allianceSwitchLabel );

		globals::g_autonDropdown = lv_dropdown_create( globals::g_tTabMain );

		lv_dropdown_set_options( globals::g_autonDropdown, g_sValidAutons );

		lv_obj_add_event_cb( globals::g_autonDropdown, fc_autonSwithcer_callback, LV_EVENT_ALL, nullptr );
		lv_obj_set_pos( globals::g_autonDropdown, 220, 0 );

		globals::g_toggleCountDropdown = lv_dropdown_create( globals::g_tTabMain );

		lv_dropdown_set_options( globals::g_toggleCountDropdown, "0\n1\n2\n" );

		lv_obj_add_event_cb( globals::g_toggleCountDropdown, fc_toggleCount_callback, LV_EVENT_ALL, nullptr );
		lv_obj_set_pos( globals::g_toggleCountDropdown, 320, 0 );

		pros::Task screenUpdateTask( xfc::fc_updateMainScreen );
	}

	void fc_vis_init()
	{
		// creates tabber and tab buttons
		globals::g_tTabber = lv_tabview_create( lv_scr_act(), LV_DIR_TOP, 10 );
		globals::g_tTabBtns = lv_tabview_get_tab_btns( globals::g_tTabber );

#ifndef TABBER_VISIBLE_ON_START
		// make buttons invisible by default
		lv_obj_add_flag( globals::g_tTabBtns, LV_OBJ_FLAG_HIDDEN );
#endif

		// styling
		lv_obj_set_style_bg_color( globals::g_tTabBtns, lv_palette_darken( LV_PALETTE_GREY, 3 ), 0 );
    	lv_obj_set_style_text_color( globals::g_tTabBtns, lv_palette_lighten( LV_PALETTE_GREY, 5 ), 0 );
		lv_obj_set_size( globals::g_tTabBtns, 200, 25 );

		globals::g_tTabMain = lv_tabview_add_tab( globals::g_tTabber, "Main" );
		globals::g_tTabCon = lv_tabview_add_tab( globals::g_tTabber, "Console" );

		// make the buttons aligned to the right
		lv_obj_align( globals::g_tTabBtns, LV_ALIGN_TOP_RIGHT, 0, 0 );

		lv_obj_clear_flag( lv_tabview_get_content( globals::g_tTabber ), LV_OBJ_FLAG_SCROLLABLE );

		// fc_scroll_to_console();
		fc_vis_setupMain();
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize()
{	
	xfc::fc_vis_init();
	xfc::fc_log_init();

	if ( xfc::globals::g_iGameState != xfc::E_GAMESTATE_INIT )
	{
		xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "NEW STATE: INIT\n" );
		xfc::globals::g_iGameState = xfc::E_GAMESTATE_INIT;
	}

	xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "Hewwo :3 I am " botname "!!!\n" );
	xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "-- Welcome to " libname " (configured for " gamename ") --\n" );
	//fc_log( logTypes::Info, false, false, __func__, "ich bin das krankenhaus" );
	xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "  (c) 2026 funniman.exe\n" );
	xfc::fc_log( xfc::logTypes::Debug, false, true, __func__, "Init Start\n" );

	bool okToCalibrate = xfc::fc_checkSmartDeviceInstalled( IMUPort );

	if ( okToCalibrate )
	{
		xfc::fc_log( xfc::logTypes::Debug, false, true, __func__, "Calibrating IMU...\n" );
		xfc::globals::g_iImu.reset();

		while ( xfc::globals::g_iImu.is_calibrating() ) { pros::delay( 20 ); }

		xfc::fc_log( xfc::logTypes::Info, false, true, __func__, "IMU finished calibrating\n" );

#ifdef __XFC_USE_LEMLIB
		okToCalibrate = xfc::fc_checkSmartDeviceInstalled( MGLeft1Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( MGLeft2Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( MGLeft3Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( MGRight1Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( MGRight2Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( MGRight3Port );
		okToCalibrate &= xfc::fc_checkSmartDeviceInstalled( VertTrackingPort );

		if ( okToCalibrate )
		{
			xfc::fc_log( xfc::logTypes::Debug, false, true, __func__, "Calibrating LemLib Chassis...\n" );
			xfc::globals::g_cChassis.calibrate();
		}
		else
			xfc::fc_log( xfc::logTypes::Warning, false, true, __func__, "Skipping LemLib Calibration (some components not installed)\n" );
#endif
	}
	else
		xfc::fc_log( xfc::logTypes::Warning, false, true, __func__, "Skipping IMU Calibration (not installed)\n" );
	
	xfc::fc_initInput();

	pros::Task batteryLoop( xfc::fc_batteryLoop );

	xfc::fc_startup();
}

/// @brief Runs destruction/deinitialization code. Cleans up variables.
void destruct()
{
	if ( xfc::globals::g_iGameState != xfc::E_GAMESTATE_SHUTDOWN )
	{
		xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "NEW STATE: SHUTDOWN\n" );
		xfc::globals::g_iGameState = xfc::E_GAMESTATE_SHUTDOWN;
	}

	xfc::fc_shutdown();
	
	xfc::fc_deinitInput();
	xfc::fc_log_deinit();
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize()
{
	if ( xfc::globals::g_iGameState != xfc::E_GAMESTATE_COMPINIT )
	{
		xfc::fc_log( xfc::logTypes::Info, false, false, __func__, "NEW STATE: COMPETITION INIT\n" );
		xfc::globals::g_iGameState = xfc::E_GAMESTATE_COMPINIT;
	}

	xfc::globals::g_bIsCompetitionMatch = true;
	xfc::fc_log( xfc::logTypes::Info, false, true, __func__, "Comp Init finished, waiting for match controller...\n" );
}