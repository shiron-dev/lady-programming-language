NAME	=	lady-programming-language
EXENAME = laby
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

ifeq ($(OS),Windows_NT)
  EXEEXT = .exe
endif

$(EXENAME):directories $(OBJECTS)
	cpplint --filter=-legal,-build/c++11,-build/include_subdir --exclude=include --recursive src/
	$(CXX) -I$(INCLUDE) -o $@$(EXEEXT) $(OBJECTS)

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@ -c $<

directories:
	-@mkdir $(EXEDIR)
	-@mkdir $(OBJDIR)

#make run
run: $(EXENAME)
	./$(EXENAME)$(EXEEXT)

#make clean
.PHONY: clean
clean: 
	-@rm $(EXEDIR)/* 