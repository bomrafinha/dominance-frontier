all:
	@$(MAKE) -C df_engine

run:
	@$(MAKE) -C df_engine run

sanitize:
	@$(MAKE) -C df_engine sanitize

clean:
	@$(MAKE) -C df_engine clean

.PHONY: all run sanitize clean

