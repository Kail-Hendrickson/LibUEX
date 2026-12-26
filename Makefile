NAME = LibUEX.so

.DEFAULT_GOAL := all

.SILENT:

CC = gcc
CXX = g++

CFFLAGS = -O3 -fno-strict-aliasing -MMD -MP -fgcse-sm \
	-fgcse-las -fira-loop-pressure -fira-hoist-pressure \
	-fconserve-stack -fno-math-errno -I./headers \
	-I./external/mimalloc/include -ftls-model=global-dynamic \
	-fPIC -fcf-protection=full -fzero-call-used-regs=used-gpr \
	-fno-delete-null-pointer-checks -fno-strict-overflow \
	-ftrivial-auto-var-init=zero -fzero-init-padding-bits=all \
	-U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=3 -fstrict-flex-arrays=3 \
	-fstack-clash-protection -fstack-protector-strong -nostdlib \
	-lgcc -I./src/I_Include -I./src/Arch/AMD64

CFLAGS   = $(CFFLAGS) -std=gnu23
CXXFLAGS = $(CFFLAGS) -std=gnu++20 -fimplicit-constexpr

LDFLAGS = -Wl,-z,noexecstack -Wl,-z,relro -Wl,-z,now \
	-Wl,--as-needed -Wl,--no-copy-dt-needed-entries -shared \
	-Wl,--exclude-libs,ALL

EXCLUDES = ./external/mimalloc/%
CREINCLUDES = ./external/mimalloc/src/static.c

CSRCS   := $(shell find . -type f -name '*.c')
CXXSRCS := $(shell find . -type f -name '*.cpp')

CSRCS   := $(filter-out $(EXCLUDES), $(CSRCS)) $(CREINCLUDES)
CXXSRCS := $(filter-out $(EXCLUDES), $(CXXSRCS))

COBJS   := $(CSRCS:.c=.o)
CXXOBJS := $(CXXSRCS:.cpp=.o)

OBJS = $(COBJS) $(CXXOBJS)

.PHONY: all clean

all: $(NAME)

./external/%.o: CFFLAGS += -w

$(NAME): $(OBJS)
	$(CXX) $(LDFLAGS) $(OBJS) -o $(NAME)
	echo "Built Project"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	echo "$(notdir $<) done..."

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
	echo "$(notdir $<) done..."

clean:
	rm -f $(OBJS) $(NAME) $(OBJS:.o=.d)
	echo "Cleaned Project"

-include $(OBJS:.o=.d)