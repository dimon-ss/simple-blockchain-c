CC       = gcc
CFLAGS   = -Wall -Wextra -g -Wno-deprecated-declarations
COVFLAGS = --coverage -Wno-deprecated-declarations
LIBS     = -lssl -lcrypto
TARGET   = blockchain
COV_DIR  = .cov_tmp

FUNC_DIR = func
TEST_DIR = test

SRCS      = main.c $(FUNC_DIR)/blockchain_func.c $(FUNC_DIR)/blockchain_file.c
TEST_SRCS = $(TEST_DIR)/test.c $(FUNC_DIR)/blockchain_func.c $(FUNC_DIR)/blockchain_file.c

.PHONY: all clean test coverage run

all: $(TARGET)

$(TARGET): $(SRCS) $(FUNC_DIR)/blockchain.h
	$(CC) $(CFLAGS) -I$(FUNC_DIR) -o $@ $(SRCS) $(LIBS)

test: $(TEST_SRCS) $(FUNC_DIR)/blockchain.h
	$(CC) $(COVFLAGS) -I$(FUNC_DIR) -o test_runner $(TEST_SRCS) $(LIBS)
	./test_runner

coverage:
	rm -rf $(COV_DIR)
	mkdir -p $(COV_DIR)
	# Копируем исходники, заголовки и тесты
	cp $(FUNC_DIR)/blockchain_func.c $(FUNC_DIR)/blockchain_file.c $(FUNC_DIR)/blockchain.h $(COV_DIR)/
	cp $(TEST_DIR)/test.c $(COV_DIR)/
	# Собираем и запускаем внутри .cov_tmp
	cd $(COV_DIR) && \
		$(CC) $(COVFLAGS) -I. -o test_cov test.c blockchain_func.c blockchain_file.c $(LIBS) && \
		./test_cov && \
		gcov *.gcno > /dev/null && \
		gcov *.gcno 2>&1 | grep "Lines executed:" | tail -1

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) test_runner
	rm -f *.gcno *.gcda *.gcov
	rm -rf $(COV_DIR)
	rm -f blockchain.txt

