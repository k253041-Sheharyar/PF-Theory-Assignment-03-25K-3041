#include<stdio.h>
#include<string.h>

struct employee{
	int id;
	char name[50];
	char desig[50];
	float salary;
};

void displayEmp(struct employee e[], int n);
void HighestSalary(struct employee e[], int n);
void searchEmp(struct employee e[], int n, int ch);
void applyBonus(struct employee e[], int n, float min_salary, float bonus);
int main(){
	int n, ch, i;
	float min_salary, bonus;
	printf("Enter number of employees:\n");
	scanf("%d", &n);
	
	struct employee e[n];
	getchar();
	for(i=0; i<n; i++){
		printf("Employee ID:\n");
		scanf("%d", &e[i].id);
		getchar();
		
		printf("Employee name:\n");
		fgets(e[i].name, 50, stdin);
		e[i].name[strcspn(e[i].name, "\n")] = '\0';
		
		printf("Designation:\n");
		fgets(e[i].desig, 50, stdin);
		e[i].desig[strcspn(e[i].desig, "\n")] = '\0';
		
		printf("Salary:\n");
		scanf("%f", &e[i].salary);
		getchar();
	}
	
	displayEmp(e, n);
	HighestSalary(e, n);
	
	printf("1.Search by ID\n2.Search by name:\n");
	scanf("%d", &ch);
	getchar();
	searchEmp(e, n, ch);
	
	min_salary = 50000;
	bonus = 10;
	applyBonus(e, n, min_salary, bonus);
	
	printf("After bonus:\n");
	displayEmp(e, n);
	
	return 0;
}

void displayEmp(struct employee e[], int n){
	int i;
	printf("\nEmployee Records:\n");
	printf("ID\tName\t\tDesignation\tSalary\n");
	for(i=0; i<n; i++){
		printf("%d\t%-10s\t%-10s\t%.2f\n", e[i].id, e[i].name, e[i].desig, e[i].salary);
	}
}

void HighestSalary(struct employee e[], int n){
	int i, maxIndex=0;
	for(i=1; i<n; i++){
		if(e[i].salary > e[maxIndex].salary){
			maxIndex = i;
		}
	}
	printf("Employee with Highest Salary:\n");
	printf("ID: %d\n", e[maxIndex].id);
	printf("Name: %s\n", e[maxIndex].name);
	printf("Designation: %s\n", e[maxIndex].desig);
	printf("Salary: %.2f\n", e[maxIndex].salary);
}

void searchEmp(struct employee e[], int n, int ch){
	int i;
	if(ch == 1){
        int ID;
        printf("\nEnter Employee ID to search: ");
        scanf("%d", &ID);
        for (i=0; i<n; i++) {
            if (e[i].id == ID) {
                printf("Employee Found:\n");
                printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n", e[i].id, e[i].name, e[i].desig, e[i].salary);
                return;
            }
        }
        printf("Employee with ID %d not found.\n", ID);
    }
    else if(ch == 2){
    	char name_find[50];
        printf("\nEnter Employee Name to search (case-sensitive): ");
        fgets(name_find, 50, stdin);
		name_find[strcspn(name_find, "\n")] = '\0'; 
        for (i=0; i<n; i++) {
            if (strcmp(e[i].name, name_find) == 0) {
                printf("Employee Found:\n");
                printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n", e[i].id, e[i].name, e[i].desig, e[i].salary);
                return;
            }
        }
        printf("Employee with Name '%s' not found.\n", name_find);
	}
	else{
		printf("Invalid input.\n");
		return;
	}
}

void applyBonus(struct employee e[], int n, float min_salary, float bonus){
	int i;
	for(i=0; i<n; i++){
		if (e[i].salary < min_salary) {
            e[i].salary += e[i].salary * (bonus/100);
        }
	}
}

