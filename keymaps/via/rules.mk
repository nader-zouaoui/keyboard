VIA_ENABLE = yes

ifeq ($(strip $(OLED_ENABLE)), yes)
    SRC += display.c
endif
