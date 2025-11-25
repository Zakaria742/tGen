#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <time.h>
#include "../include/gen.h"

#define DELIM ",\n"
#define DELIM2 ",\n "

void loop(int , int , char **, char **,FILE*);

int main(int argc, char **argv){

	if( argc < 4 ){
		fprintf(stderr, "Usage : tGen <rows> <cols> <title>\n");
		exit(-1);
	}

	FILE *table = fopen(argv[3], "w");
	int rows = atoi(argv[1]);
	int cols = atoi(argv[2]);
	char *titles = (char*)calloc(512, sizeof(char));
	char *types = (char*)calloc(512, sizeof(char));

	printf("Write down the %d header titles seperated by commas : \n", cols);
	read(STDIN_FILENO, titles, 512);
	puts("Write down the type of every header (prim, int, str, date, float): ");
	read(STDIN_FILENO, types, 512);

	char **headers = seperate(titles, cols, DELIM);
	char **typesArray = seperate(types, cols, DELIM2);

	writeToFile(table, headers, cols);

	loop(rows, cols, typesArray, headers, table);

	free(titles);
	freeArray(headers, cols);
	free(types);

	fclose(table);

	return 0;
}


void loop(int rows, int cols, char **typesArray, char **fields, FILE* table){
	srand(time(0));
	FILE *names = fopen("Pattern.txt", "r");
	char line[512];
	char **headers = createMatrix(rows, cols);

	unsigned int *ranges = (unsigned int*)calloc(cols, sizeof(unsigned int));
	for(int k = 0; k < cols; k++){
		if(strcmp(typesArray[k], "int") == 0){
			int range;
			printf("Please enter the range for the field %s\n", fields[k]);
			scanf("%d", &range);
			ranges[k] = range; 
		}
	}

	for(int i = 1; i <= rows; i++){

		for(int j = 0; j < cols; j++){
			char *type = tolow(typesArray[j]);
			if(strcmp("str", type) == 0){


				char *name = strtok(fgets(line, 512, names), "\n");

				if(name == NULL){
					fseek(names, 0, SEEK_SET);
					name = strtok(fgets(line, 512, names), "\n");
				}
				strcpy(headers[j], name);
			}
			else if(strcmp("int", type) == 0){

				char *srange = itos(rand() % ranges[j]);
				strcpy(headers[j], srange);
				free(srange);
			}
			else if(strcmp("float", type) == 0){
				char *sfrange = itos(rand() % ranges[j]);
				strcpy(headers[j], sfrange);
				free(sfrange);
			}
			else if (strcmp("date", type) == 0){
				int day = rand() % 28 + 1;
				int month = rand() % 11 + 1;
				int year = 2000 + rand() % 25;
				char *date = (char*)calloc(12, sizeof(char));
				sprintf(date, "%d/%d/%d", day, month, year);
				strcpy(headers[j], date);
				free(date);
			}
			else if(strcmp("prim", type) == 0){
				strcpy(headers[j], itos(i));
			}
			else{
				printf("%s\n", typesArray[j]);
				printError("Type not recoginzed", EINVAL);
				break;
			}
			free(type);
		}
		writeToFile(table, headers, cols);
	}
	freeArray(headers, cols);
	free(ranges);
	fclose(names);
}
