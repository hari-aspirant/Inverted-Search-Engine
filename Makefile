
a.out: main.o validate.o create_database.o display_database.o search.o save_database.o update_database.o
	gcc main.o validate.o create_database.o display_database.o search.o save_database.o update_database.o -o a.out

main.o: main.c header.h
	gcc -c main.c -o main.o

validate.o: validate.c header.h
	gcc -c validate.c -o validate.o

create_database.o: create_database.c header.h
	gcc -c create_database.c -o create_database.o

display_database.o: display_database.c header.h
	gcc -c display_database.c -o display_database.o

search.o: search.c header.h
	gcc -c search.c -o search.o

save_database.o: save_database.c header.h
	gcc -c save_database.c -o save_database.o

update_database.o: update_database.c header.h
	gcc -c update_database.c -o update_database.o

clean:
	rm -f *.o a.out

.PHONY: clean