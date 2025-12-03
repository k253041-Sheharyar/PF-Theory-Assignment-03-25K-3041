#include<stdio.h>

void calcFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets);
int main(){
	int fuel = 1000;
	int consumption = 150;
	int recharge = 50;
	int solarBonus = 200;
	int totalPlanets = 6;
	
	printf("Spacecraft Fuel Simulation:\n");
	calcFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);
	
	return 0;
}

void calcFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
	if(fuel <= 0){
		printf("Fuel Finished!!\n");
		return;
	}
	if(planet > totalPlanets){
		printf("Mission successful!\n");
		return;
	}
	
	fuel -= consumption;
	fuel += recharge;
	if(planet % 4 == 0){
		fuel += solarBonus;
	}
	
	if(fuel < 0){
		fuel = 0;
	}
	
	printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
	
	calcFuel(fuel, consumption, recharge, solarBonus, planet+1, totalPlanets);
}
