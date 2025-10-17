#pragma once
#include "framework.h"

namespace FortRuntimeOptions {
	bool GetIsDiscoverInLobbyEnabled(UWidget* ContextWidget) {
		Log("GetIsDiscoverInLobbyEnabled called!");
		return true;
	}

	void Hook() {
		//MH_CreateHook((LPVOID)(ImageBase + 0x1600B44), GetIsDiscoverInLobbyEnabled, nullptr);

		Log("Hooked FortRuntimeOptions!");
	}
}