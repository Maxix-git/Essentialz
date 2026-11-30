#include "Display.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>

#ifdef GEODE_IS_ANDROID
#include <jni.h>
#include <Geode/cocos/platform/android/jni/JniHelper.h>
#endif

using namespace geode::prelude;

namespace ez::display {

#ifdef GEODE_IS_ANDROID

namespace {

	JNIEnv* getEnv() {
		JavaVM* vm = JniHelper::getJavaVM();
		if (!vm) return nullptr;
		JNIEnv* env = nullptr;
		if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) return nullptr;
		return env;
	}

	// Returns true if a Java exception was pending. It gets cleared so later JNI calls stay safe.
	bool failed(JNIEnv* env, char const* step) {
		if (!env->ExceptionCheck()) return false;
		env->ExceptionClear();
		log::warn("JNI call failed: {}", step);
		return true;
	}

	// The GL view GD renders into: Cocos2dxGLSurfaceView.getInstance()
	jobject getGlView(JNIEnv* env) {
		JniMethodInfo mi;
		if (!JniHelper::getStaticMethodInfo(
				mi,
				"org/cocos2dx/lib/Cocos2dxGLSurfaceView",
				"getInstance",
				"()Lorg/cocos2dx/lib/Cocos2dxGLSurfaceView;")) {
			env->ExceptionClear();
			log::warn("Could not find Cocos2dxGLSurfaceView.getInstance");
			return nullptr;
		}
		jobject view = env->CallStaticObjectMethod(mi.classID, mi.methodID);
		env->DeleteLocalRef(mi.classID);
		if (failed(env, "Cocos2dxGLSurfaceView.getInstance()") || !view) return nullptr;
		return view;
	}

} // namespace

Info query() {
	Info info;
	JNIEnv* env = getEnv();
	if (!env) return info;

	jobject view = getGlView(env);
	if (!view) return info;

	jclass viewCls = env->GetObjectClass(view);
	jmethodID getDisplay = env->GetMethodID(viewCls, "getDisplay", "()Landroid/view/Display;");
	if (!getDisplay) {
		failed(env, "find View.getDisplay");
		return info;
	}
	jobject display = env->CallObjectMethod(view, getDisplay);
	if (failed(env, "View.getDisplay()") || !display) return info;

	jclass displayCls = env->FindClass("android/view/Display");
	jmethodID getRate = env->GetMethodID(displayCls, "getRefreshRate", "()F");
	if (!getRate) {
		failed(env, "find Display.getRefreshRate");
		return info;
	}
	info.currentHz = env->CallFloatMethod(display, getRate);
	if (failed(env, "Display.getRefreshRate()")) return info;
	info.maxHz = info.currentHz;
	info.ok = true;

	// All refresh rates the screen can run at (Android 6+)
	jmethodID getModes = env->GetMethodID(displayCls, "getSupportedModes", "()[Landroid/view/Display$Mode;");
	if (!getModes) {
		env->ExceptionClear();
		return info;
	}
	auto modes = static_cast<jobjectArray>(env->CallObjectMethod(display, getModes));
	if (failed(env, "Display.getSupportedModes()") || !modes) return info;

	jclass modeCls = env->FindClass("android/view/Display$Mode");
	jmethodID modeRate = env->GetMethodID(modeCls, "getRefreshRate", "()F");
	if (!modeRate) {
		failed(env, "find Display.Mode.getRefreshRate");
		return info;
	}
	jsize count = env->GetArrayLength(modes);
	for (jsize i = 0; i < count; ++i) {
		jobject mode = env->GetObjectArrayElement(modes, i);
		if (!mode) continue;
		info.maxHz = std::max(info.maxHz, env->CallFloatMethod(mode, modeRate));
		env->DeleteLocalRef(mode);
	}
	failed(env, "reading display modes");
	return info;
}

bool requestRefreshRate(float hz) {
	JNIEnv* env = getEnv();
	if (!env) return false;

	jobject view = getGlView(env);
	if (!view) return false;

	jclass viewCls = env->GetObjectClass(view);
	jmethodID getHolder = env->GetMethodID(viewCls, "getHolder", "()Landroid/view/SurfaceHolder;");
	if (!getHolder) {
		failed(env, "find SurfaceView.getHolder");
		return false;
	}
	jobject holder = env->CallObjectMethod(view, getHolder);
	if (failed(env, "SurfaceView.getHolder()") || !holder) return false;

	jclass holderCls = env->FindClass("android/view/SurfaceHolder");
	jmethodID getSurface = env->GetMethodID(holderCls, "getSurface", "()Landroid/view/Surface;");
	if (!getSurface) {
		failed(env, "find SurfaceHolder.getSurface");
		return false;
	}
	jobject surface = env->CallObjectMethod(holder, getSurface);
	if (failed(env, "SurfaceHolder.getSurface()") || !surface) return false;

	jclass surfaceCls = env->FindClass("android/view/Surface");

	// Android 12+: setFrameRate(rate, compatibility = DEFAULT (0), changeStrategy = ALWAYS (1))
	jmethodID set3 = env->GetMethodID(surfaceCls, "setFrameRate", "(FII)V");
	if (set3) {
		env->CallVoidMethod(surface, set3, hz, 0, 1);
		return !failed(env, "Surface.setFrameRate(float, int, int)");
	}
	env->ExceptionClear(); // expected on Android 11

	// Android 11: setFrameRate(rate, compatibility = DEFAULT (0))
	jmethodID set2 = env->GetMethodID(surfaceCls, "setFrameRate", "(FI)V");
	if (set2) {
		env->CallVoidMethod(surface, set2, hz, 0);
		return !failed(env, "Surface.setFrameRate(float, int)");
	}
	env->ExceptionClear();
	log::warn("Surface.setFrameRate is not available (needs Android 11+)");
	return false;
}

#else // not Android

Info query() {
	return {};
}

bool requestRefreshRate(float) {
	return false;
}

#endif

} // namespace ez::display
