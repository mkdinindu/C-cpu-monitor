CFLAGS=-Wall	-g

make:
	make hello
	./hello
clean:
	rm	-f	hello
	echo	"Cleaned"
