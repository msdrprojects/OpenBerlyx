# OpenBerlyx Boot Configuration

BUILD_DIR ?= ../build/boot

all: $(BUILD_DIR)/limine.cfg

$(BUILD_DIR)/limine.cfg: limine.cfg
	@mkdir -p $(BUILD_DIR)
	cp $< $@

clean:
	rm -f $(BUILD_DIR)/limine.cfg
