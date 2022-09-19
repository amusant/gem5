
JOB_COUNT= 10
androidv6_source:
	mkdir -p android
	cd android && repo init --depth=1 -u https://android.googlesource.com/platform/manifest -b android-6.0.1_r63 && repo sync -c -j$(JOB_COUNT)
	