ccflags-y += -O3 \
    -DLZ4_FREESTANDING=1 \
    -DLZ4_FAST_DEC_LOOP=1

obj-$(CONFIG_LZ4_COMPRESS) += lz4.o
obj-$(CONFIG_LZ4HC_COMPRESS) += lz4hc.o
obj-$(CONFIG_LZ4_DECOMPRESS) += lz4.o

ifeq ($(CONFIG_ARM64),y)
obj-$(CONFIG_LZ4_DECOMPRESS) += lz4armv8.o lz4accel.o
endif
