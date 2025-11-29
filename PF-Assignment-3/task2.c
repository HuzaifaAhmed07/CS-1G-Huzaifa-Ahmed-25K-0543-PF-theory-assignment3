#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {
    
    if (fuel <= 0) {
        printf("Mission failed! Fuel exhausted before reaching Planet %d.\n", planet);
        return 0;
    }
    if (planet > totalPlanets) {
        printf("Mission successful! All planets visited.\n");
        return 1;
    }

    

    
    fuel -= consumption;

    
    fuel += recharge;

    
    if (planet % 4 == 0) {
        fuel += solarBonus;
        printf("Solar Recharge activated at Planet %d! +%d fuel.\n", planet, solarBonus);
    }


    if (fuel < 0) fuel = 0;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    
    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int fuel = 500;          
    int consumption = 60;    
    int recharge = 15;       
    int solarBonus = 100;    
    int totalPlanets = 10;   

    printf("Starting Spacecraft Fuel Simulation:\n");

    int result = calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    if (result)
        printf("Spacecraft successfully completed the mission!\n");
    else
        printf("Spacecraft could NOT complete the mission.\n");

    return 0;
}
