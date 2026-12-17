# Build every lab: make
# Remove binaries and generated files: make clean

LABOSI = lab3 lab4

.PHONY: all clean $(LABOSI)

all: $(LABOSI)

$(LABOSI):
	$(MAKE) -C $@

clean:
	for d in $(LABOSI); do $(MAKE) -C $$d obrisi; done
