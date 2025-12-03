#include<stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets,int count){
    if(fuel<=0){
        printf("\nRan out of Fuel. Stopping Journey\n");
        return;
    }

    if(planet>totalPlanets){
        printf("\nVisited All Planets. Stopping Journey\n");
        return;
    }

    fuel-=consumption;

    fuel += recharge;

    if(count!=0&&count%4==0){
        fuel+= solarBonus;
        count = 0;
        printf("\nApplying Solar Charge\n");
    }

    count++;

    printf("\nPlanet %d:Fuel Remaining: %d",planet,fuel);

    planet++;

    calculateFuel(fuel,  consumption,recharge,solarBonus,planet,totalPlanets,count);
}

int main(){

    int fuel=10000,consumption=1000,recharge=250,solarBonus=1,planet=1,totalPlanets=9;

    int count=0;

    calculateFuel(fuel, consumption,  recharge, solarBonus,planet,totalPlanets,count);

    return 0;
}

/*
1. Fixed amount of fuel consumed
2. Gained some fule due to some gravity fields
3. After 4 stops, fuel reserves increased
4. */