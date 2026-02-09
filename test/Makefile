# List of test directories
TEST_DIRS = events datapool packets time control io

.PHONY: all clean test $(TEST_DIRS)

all: test

clean:
	@for dir in $(TEST_DIRS); do \
		echo "Cleaning $$dir..."; \
		$(MAKE) -C $$dir clean; \
	done

test:
	@for dir in $(TEST_DIRS); do \
		echo "Testing $$dir..."; \
		$(MAKE) -C $$dir test; \
	done
