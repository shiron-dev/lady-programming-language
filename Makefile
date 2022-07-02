NAME	=	lady-programming-language
EXENAME = laby
SRCS	=	Shapes.cpp main.cpp
LANG	=	ja_JP.utf8

CXX     = g++
CXXFLAGS = -std=c++17 -Wall -Werror

SRCDIR   = ./src
INCLUDE  = ./include
EXEDIR   = ./bin
OBJDIR   = $(EXEDIR)/obj

SRCDIRS  = $(shell find $(SRCDIR) -type d)
SOURCES  = $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.cpp))
OBJDIRS  = $(SOURCES:$(SRCDIR)/%=%)
OBJECTS  = $(addprefix $(OBJDIR)/, $(OBJDIRS:.cpp=.o))

ifeq ($(OS),Windows_NT)
  EXEEXT = .exe
endif

$(EXENAME):directories $(OBJECTS)
	cpplint --filter=-legal,-build/c++11,-build/include_subdir --exclude=include --recursive src/
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@$(EXEEXT) $(OBJECTS)

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	-@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@ -c $<

directories:
	-@mkdir -p $(EXEDIR)
	-@mkdir -p $(OBJDIRS)


#make run
run: $(EXENAME)
	./$(EXENAME)$(EXEEXT)

#make clean
.PHONY: clean
clean: 
	-@rm -r $(EXEDIR)/* 