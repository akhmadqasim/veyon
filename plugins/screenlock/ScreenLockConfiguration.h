// SPDX-FileCopyrightText: 2026 Tobias Junghans <tobydox@veyon.io>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "Configuration/Proxy.h"
#include "VeyonConfiguration.h"

#define FOREACH_SCREEN_LOCK_CONFIG_PROPERTY(OP) \
	OP(ScreenLockConfiguration, m_configuration, QString, backgroundImage, setBackgroundImage, "BackgroundImage", "ScreenLock", QString(), Configuration::Property::Flag::Advanced)

DECLARE_CONFIG_PROXY(ScreenLockConfiguration, FOREACH_SCREEN_LOCK_CONFIG_PROPERTY)
