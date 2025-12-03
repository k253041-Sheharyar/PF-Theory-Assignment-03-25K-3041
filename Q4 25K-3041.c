#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastAccess;   
};

int main() {
    int i, j, capacity, Q;
    scanf("%d %d", &capacity, &Q);

    struct Book shelf[capacity];
    int count = 0, timer = 0;

    for (i = 0; i < Q; i++) {

        char op[10];
        int x, y;
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            timer++;

            int found = -1;
            for (j = 0; j < count; j++) {
                if (shelf[j].id == x) {
                    found = j;
                    break;
                }
            }

            if (found != -1) {
                shelf[found].popularity = y;
                shelf[found].lastAccess = timer;
            }
            else {
                
                if (count < capacity) {
                    
                    shelf[count].id = x;
                    shelf[count].popularity = y;
                    shelf[count].lastAccess = timer;
                    count++;
                }
                else {
                    
                    int lruIndex = 0;
                    for (j = 1; j < count; j++) {
                        if (shelf[j].lastAccess < shelf[lruIndex].lastAccess) {
                            lruIndex = j;
                        }
                    }

                    
                    shelf[lruIndex].id = x;
                    shelf[lruIndex].popularity = y;
                    shelf[lruIndex].lastAccess = timer;
                }
            }
        }

        else if (strcmp(op, "ACCESS") == 0) {
            scanf("%d", &x);
            timer++;

            int found = -1;
            for (j = 0; j < count; j++) {
                if(shelf[j].id == x) {
                    found = j;
                    break;
                }
            }

            if(found == -1) {
                printf("-1\n");
            }
            else{
                shelf[found].lastAccess = timer;
                printf("%d\n", shelf[found].popularity);
            }
        }
    }

    return 0;
}

