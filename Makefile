NAME	=	lady-programming-language
SRCS	=	Shapes.cpp main.cpp
LANG	=	ja_JP.utf8

CXX     = g++
CXXFLAGS = -std=c++17

SRCDIR   = ./src
INCLUDE  = ./include
EXEDIR   = ./bin
OBJDIR   = $(EXEDIR)/obj

SOURCES  = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS  = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.cpp=.o)))

$(warning OBJECTS = $(OBJDIR))

$(NAME):directories $(OBJECTS)
	$(CXX) -I$(INCLUDE) -o $@.exe $(OBJECTS)

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@ -c $<

directories:
	-@mkdir $(EXEDIR)
	-@mkdir $(OBJDIR)

#make run
run: $(NAME)
	./$(NAME).exe

#make clean
.PHONY: clean
clean: 
	-@rm $(EXEDIR)/* 