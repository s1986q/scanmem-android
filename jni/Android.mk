LOCAL_PATH:= $(call my-dir)
include $(CLEAR_VARS)
LOCAL_CFLAGS += -std=gnu99 -Wall -O2 -g
LOCAL_SRC_FILES = commands.c \
    ptrace.c \
    handlers.c \
    list.c \
    maps.c \
    scanmem.c \
    scanroutines.c \
    sets.c \
    show_message.c \
    targetmem.c \
    value.c \
       getline.c
       
LOCAL_MODULE := libmemscan
include $(BUILD_STATIC_LIBRARY)
include $(CLEAR_VARS)
LOCAL_CFLAGS += -std=gnu99 -Wall -O2 -g
LOCAL_SRC_FILES = menu.c \
    main.c \
    readline.c
LOCAL_STATIC_LIBRARIES := memscan
LOCAL_LDLIBS :=-lm
LOCAL_MODULE := scanmem

include $(BUILD_EXECUTABLE)
