# Trình biên dịch và chuẩn C++20
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

# Tên file thực thi xuất ra
TARGET = bin/PlantsVsZombiesFusion.exe

# Đường dẫn tương đối trỏ vào thư mục Raylib cục bộ của bạn
INCLUDES = -Iexternal/raylib/include
LDFLAGS = -Lexternal/raylib/lib
LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

# MẸO TOÁN HỌC: Tự động quét file .cpp ở thư mục src và sâu thêm 2 cấp thư mục con
SOURCES := src/main.cpp \
           $(wildcard src/*/*.cpp) \
           $(wildcard src/*/*/*.cpp)

# Chuyển đổi danh sách file .cpp thành file .o (Object files)
OBJECTS := $(SOURCES:.cpp=.o)

# Lệnh chạy mặc định
all: $(TARGET)

# Liên kết các file .o để tạo ra file .exe
$(TARGET): $(OBJECTS)
	@if not exist "bin" mkdir bin
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS) $(LIBS)
	@echo  --- BUILD THANH CONG! File game nam trong thu muc bin/ ---

# Biên dịch từng file .cpp thành .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Lệnh dọn dẹp các file rác sau khi build xong (Gõ mingw32-make clean)
clean:
	@if exist src\*.o del /q /s src\*.o
	@if exist bin del /q /s bin\*