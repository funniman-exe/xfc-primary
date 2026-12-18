#pragma once

#include <cstdint>

namespace xfc
{
    void fc_updateControls();

    void fc_initInput();
    void fc_deinitInput();

	void fc_imuCorrectionLoop();

    bool fc_checkSmartDeviceInstalled( int16_t port );
}