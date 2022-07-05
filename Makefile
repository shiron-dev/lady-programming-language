NAME	=	lady-programming-language
EXENAME = lady
SRCS	=	Shapes.cpp main.cpp
LANG	=	ja_JP.utf8

CXX     = g++
CXXFLAGS_DEBUG = -Wall -Werror -g -O0
CXXFLAGS_RELEASE =
CXXFLAGS = -std=c++17 $(CXXFLAGS_DEBUG)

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
else
	ifeq ($(OS),)
  	EXEEXT = .out
	endif
endif

$(EXENAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@$(EXEEXT) $(OBJECTS)

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	-@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@ -c $<

.PHONY: lint
lint:
	cpplint --filter=-legal,-build/c++11,-build/include_subdir --exclude=include --recursive src/

.PHONY: directories
directories:
	-@mkdir -p $(EXEDIR)
	-@mkdir -p $(OBJDIRS)


#make debug
.PHONY: debug
debug: lint $(EXENAME)
	./$(EXENAME)$(EXEEXT)

#make run
.PHONY: run
run: $(EXENAME)
	./$(EXENAME)$(EXEEXT)


#make clean
.PHONY: clean
clean: 
	-@rm -r $(EXEDIR)/* 
