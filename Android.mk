LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_MODULE := PojavControl
LOCAL_CPP_EXTENSION := .cpp .cc

AML_TEMPLATE_DIR := $(LOCAL_PATH)/deps/AndroidModLoader/template_of_mod
AML_PSDK_DIR := $(LOCAL_PATH)/deps/aml-psdk
GTASA_BASE_DIR := $(LOCAL_PATH)/deps/gtasa-android-plugins-base
SAUTILS_DIR := $(LOCAL_PATH)/deps/SAUtils

LOCAL_SRC_FILES := \
    main.cpp \
    PojavLayout.cpp \
    PojavRuntime.cpp \
    deps/AndroidModLoader/template_of_mod/mod/logger.cpp \
    deps/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui.cpp \
    deps/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_draw.cpp \
    deps/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_tables.cpp \
    deps/gtasa-android-plugins-base/mod/thirdparty/imgui/imgui_widgets.cpp \
    deps/gtasa-android-plugins-base/plugin-sdk/renderware/imgui/imgui_impl_renderware.cpp \
    deps/gtasa-android-plugins-base/plugin-sdk/renderware/imgui/imgui_shared.cpp

LOCAL_C_INCLUDES += \
    $(AML_TEMPLATE_DIR) \
    $(AML_PSDK_DIR) \
    $(LOCAL_PATH)/deps/json/include \
    $(GTASA_BASE_DIR) \
    $(GTASA_BASE_DIR)/plugin-sdk \
    $(GTASA_BASE_DIR)/mod/thirdparty \
    $(SAUTILS_DIR)

LOCAL_CPPFLAGS += -std=c++17 -O2 -DNDEBUG -fexceptions -frtti -fvisibility=hidden -fvisibility-inlines-hidden
LOCAL_CFLAGS += -std=c++17 -O2 -DNDEBUG
LOCAL_LDLIBS += -llog
LOCAL_LDFLAGS += -Wl,--exclude-libs,ALL

include $(BUILD_SHARED_LIBRARY)
