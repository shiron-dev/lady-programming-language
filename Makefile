NAME	=	lady-programming-language
EXENAME = lady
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

# debug
# $(warning )

ifeq ($(OS),Windows_NT)
  EXEEXT = .exe
else
	ifeq ($(OS),)
  	EXEEXT = 
	endif
endif

$(EXENAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@$(EXEEXT) $(OBJECTS)

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	-@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE) -o $@ -c $<

.PHONY: all
all: $(EXENAME)

.PHONY: lint
lint:
	cpplint --filter=-legal,-build/c++11,-build/include_subdir --exclude=include --recursive src/

.PHONY: directories
directories:
	-@mkdir -p $(EXEDIR)
	-@mkdir -p $(OBJDIRS)

#make run
.PHONY: run
run: $(EXENAME)
	./$(EXENAME)$(EXEEXT)

#make test
.PHONY: test
test: lint $(EXENAME)
	python3 src/test/test.py

#make clean
.PHONY: clean
clean: 
	-@rm -r $(EXEDIR)/* ./$(EXENAME)$(EXEEXT)

#make sample
.PHONY: sample1
sample1: $(EXENAME)
	./$(EXENAME)$(EXEEXT) samples/hello.lady --ast
.PHONY: sample2
sample2: $(EXENAME)
	./$(EXENAME)$(EXEEXT) samples/if.lady
.PHONY: sample3
sample3: $(EXENAME)
	./$(EXENAME)$(EXEEXT) samples/loop.lady
.PHONY: sample4
sample4: $(EXENAME)
	./$(EXENAME)$(EXEEXT) samples/fizzbuzz.lady
.PHONY: sample5
sample5: $(EXENAME)
	./$(EXENAME)$(EXEEXT) samples/fibo.lady
