#include "../include/gen.h"

void printError(const char *str, int err){
        errno = err;
        perror(str);
        exit(-1);
}

char **seperate(char *str, int cols, const char *delimiters){
        char **headers = (char**)calloc(cols, sizeof(char*));
        char *temp = strtok(str, delimiters);
        int entered_cols = 1;
        while(temp != NULL){
                if(entered_cols > cols){
                        printError("Number of titles entered is bigger than what was specified", EINVAL);
                }
                headers[entered_cols-1] = (char*)calloc(strlen(temp), sizeof(char));
                strcpy(headers[entered_cols-1], temp);
                entered_cols++;
                temp = strtok(NULL, delimiters);
        }
        return headers;

}

void freeArray(char **str, int cols){
        for(int i = 0; i < cols; i++){
		if(str[i] != NULL){
                	free(str[i]);
		}
        }
        free(str);
}

void writeToFile(FILE *f, char **strArray, int cols){
        for(int i = 0; i < cols-1; i++){
                fprintf(f, "%s,", strArray[i]);
        }
	fprintf(f, "%s\n", strArray[cols-1]);
}

int getLen(int number){
	int temp = number;
	int len = 0;
	while(temp != 0){
		len++;
		temp = temp / 10;
	}

	return len;
}

char* itos(int number){
	int len = getLen(number);
	int i = len;
	char *res = (char*)calloc(len+1, sizeof(char));
	while(number != 0){
		res[(i--)-1] = (number%10) + 48;
		number /= 10;
	}
	res[len] = '\0';

	return res;
}

char *tolow(char *str){
	int len = strlen(str);
	char *slow = (char*)calloc(len+1, sizeof(char));
	for(int i = 0; i < len; i++){
		if(!islower(str[i]) && isalpha(str[i])){
			slow[i] = (int)str[i] + 32;
			continue;
		}
		slow[i] = str[i];
	}
	slow[len] = '\0';

	return slow;
}

char getRandomLine(FILE *f){
	
	return (unsigned char)fgetc(f);
}

char **createMatrix(int rows, int cols){
	char **m = (char**)calloc(rows, sizeof(char*));
	for(int i = 0; i < rows; i++){
		m[i] = (char*)calloc(cols, sizeof(char));
	}

	return m;
}
