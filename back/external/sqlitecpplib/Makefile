CXX := g++
GENERALFLAGS := -std=c++11
INCLUDE := -I../SQLiteCpp/include
BUILDPATH := sqlitecpplib

SRCS := $(wildcard ../SQLiteCpp/src/*.cpp)
OBJS := $(SRCS:.cpp=.o)

sqlite3.o: ../SQLiteCpp/sqlite3/sqlite3.c
	gcc -I../SQLiteCpp/sqlite3 -c ../SQLiteCpp/sqlite3/sqlite3.c -o sqlite3.o


%.o:%.cpp
	$(CXX) $(GENERALFLAGS) $(INCLUDE) -c $< -o $@

package: $(OBJS) sqlite3.o
	ar rcs libSQLiteCpp.a $^




