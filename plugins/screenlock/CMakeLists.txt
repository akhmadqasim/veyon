include(BuildVeyonPlugin)

build_veyon_plugin(screenlock
	NAME ScreenLock
	SOURCES
	ScreenLockConfiguration.h
	ScreenLockFeaturePlugin.cpp ScreenLockFeaturePlugin.h screenlock.qrc)
