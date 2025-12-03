#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void insertLine(char ***lines, int *count, int *capacity, int index, const char *text);
void deleteLine(char ***lines, int *count, int index);
void printAll(char **lines, int count);
void shrinkToFit(char ***lines, int *capacity, int count);
void saveToFile(char **lines, int count, const char *filename);
void loadFromFile(char ***lines, int *count, int *capacity, const char *filename);
void freeAll(char ***lines, int *count, int *capacity);

int main(){
    int capacity = 2;
    int count = 0;
    char **lines = (char**)malloc(capacity * sizeof(char*));
    int choice, index;
    char buffer[1000];
    char filename[100];

    if(lines == NULL){
        printf("Memory error\n");
        return 1;
    }

    while(1){
        printf("\n1.Add Line\n2.Insert Line\n3.Delete Line\n4.Print All\n5.Shrink\n6.Save\n7.Load\n8.Exit\n");
        scanf("%d", &choice);
        getchar();

        if(choice == 1){
            if(count == capacity){
                capacity *= 2;
                lines = (char**)realloc(lines, capacity*sizeof(char*));
                if(lines == NULL){
                    printf("Memory error\n");
                    return 1;
                }
            }
            printf("Enter line: ");
            fgets(buffer, 1000, stdin);
            buffer[strcspn(buffer, "\n")] = 0;

            lines[count] = (char*)malloc(strlen(buffer)+1);
            strcpy(lines[count], buffer);
            count++;
        }

        else if(choice == 2){
            printf("Index: ");
            scanf("%d", &index);
            getchar();
            printf("Enter text: ");
            fgets(buffer, 1000, stdin);
            buffer[strcspn(buffer, "\n")] = 0;
            insertLine(&lines, &count, &capacity, index, buffer);
        }

        else if(choice == 3){
            printf("Index: ");
            scanf("%d", &index);
            deleteLine(&lines, &count, index);
        }

        else if(choice == 4){
            printAll(lines, count);
        }

        else if(choice == 5){
            shrinkToFit(&lines, &capacity, count);
        }

        else if(choice == 6){
            printf("Filename: ");
            fgets(filename, 100, stdin);
            filename[strcspn(filename, "\n")] = 0;
            saveToFile(lines, count, filename);
        }

        else if(choice == 7){
            printf("Filename: ");
            fgets(filename, 100, stdin);
            filename[strcspn(filename, "\n")] = 0;
            loadFromFile(&lines, &count, &capacity, filename);
        }

        else if(choice == 8){
            freeAll(&lines, &count, &capacity);
            break;
        }
    }
    return 0;
}

void insertLine(char ***lines, int *count, int *capacity, int index, const char *text){
    int i;
    if(index < 0 || index > *count) return;
    if(*count == *capacity){
        *capacity *= 2;
        *lines = (char**)realloc(*lines, (*capacity)*sizeof(char*));
        if(*lines == NULL){
            printf("Memory error\n");
            exit(1);
        }
    }
    for(i=*count; i>index; i--)
        (*lines)[i] = (*lines)[i-1];

    (*lines)[index] = (char*)malloc(strlen(text)+1);
    strcpy((*lines)[index], text);
    (*count)++;
}

void deleteLine(char ***lines, int *count, int index){
    int i;
    if(index < 0 || index >= *count) return;
    free((*lines)[index]);
    for(i=index; i<*count-1; i++)
        (*lines)[i] = (*lines)[i+1];
    (*count)--;
}

void printAll(char **lines, int count){
    int i;
    for(i=0;i<count;i++)
        printf("%d: %s\n", i, lines[i]);
}

void shrinkToFit(char ***lines, int *capacity, int count){
    *capacity = count;
    *lines = (char**)realloc(*lines, (*capacity)*sizeof(char*));
    if(*lines == NULL){
        printf("Memory error\n");
        exit(1);
    }
}

void saveToFile(char **lines, int count, const char *filename){
    FILE *fp = fopen(filename, "w");
    int i;
    if(fp == NULL){
        printf("File error\n");
        return;
    }
    for(i=0;i<count;i++)
        fprintf(fp, "%s\n", lines[i]);
    fclose(fp);
}

void loadFromFile(char ***lines, int *count, int *capacity, const char *filename){
    FILE *fp = fopen(filename, "r");
    char buffer[1000];
    int len;
    if(fp == NULL){
        printf("File error\n");
        return;
    }
    freeAll(lines, count, capacity);
    *capacity = 2;
    *lines = (char**)malloc((*capacity)*sizeof(char*));
    if(*lines == NULL){
        printf("Memory error\n");
        exit(1);
    }
    *count = 0;

    while(fgets(buffer, 1000, fp)){
        buffer[strcspn(buffer, "\n")] = 0;
        if(*count == *capacity){
            *capacity *= 2;
            *lines = (char**)realloc(*lines, (*capacity)*sizeof(char*));
        }
        len = strlen(buffer);
        (*lines)[*count] = (char*)malloc(len+1);
        strcpy((*lines)[*count], buffer);
        (*count)++;
    }
    fclose(fp);
}

void freeAll(char ***lines, int *count, int *capacity){
    int i;
    for(i=0;i<*count;i++)
        free((*lines)[i]);
    free(*lines);
    *lines = NULL;
    *count = 0;
    *capacity = 0;
}

