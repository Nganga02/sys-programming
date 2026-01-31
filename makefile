CC:=gcc
CFLAGS=-Wall -std=c17 -pedantic -O2 -I$(INCDIR)


LIBDIR:=./lib
FILE_IO:=./file-io
INCDIR:=./include
OBJDIR:=./obj
BINDIR:=./bin


lib_sources:= $(wildcard $(LIBDIR)/*.c)
lib_obj=$(patsubst $(LIBDIR)/%.c,$(OBJDIR)/%.o,$(lib_sources))
headers:=$(wildcard $(INCDIR)/*.h)

target01:= $(BINDIR)/copy

copy: $(target01)

$(OBJDIR):
	@mkdir -p $@
$(BINDIR):
	@mkdir -p $@

$(target01): $(FILE_IO)/copy.c $(lib_obj)| $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(LIBDIR)/%.c $(headers) | $(OBJDIR)
	$(CC) $(CFLAGS) -g -c $< -o $@