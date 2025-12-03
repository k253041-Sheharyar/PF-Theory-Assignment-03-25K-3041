#include<stdio.h>

void CalcRepay(float loan, float interest, int years, int currentYear);
int main(){
	float loan = 100000;
	float interest = 0.05;
	int years = 3;
	
	printf("Repayment schedule:\n");
	CalcRepay(loan, interest, years, 1);
	
	return 0;
}

void CalcRepay(float loan, float interest, int years, int currentYear){
	if(loan <= 0 || years == 0){
		return;
	}
	
	float installment = 20000;
	loan -= installment;
	
	if(loan <= 0){
		loan = 0;
	}
	
	loan = loan + (loan*interest);
	printf("Year %d: Remaining loan = %.2f\n", currentYear, loan);
	
	CalcRepay(loan, interest, years-1, currentYear+1);
}
