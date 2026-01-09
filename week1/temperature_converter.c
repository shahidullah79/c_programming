/*
 * Week 1 Project 4: Temperature Converter
 * Demonstrates: Functions, data type conversions, user-defined functions
 */

#include <stdio.h>

// Function declarations
double celsius_to_fahrenheit(double celsius);
double fahrenheit_to_celsius(double fahrenheit);
double celsius_to_kelvin(double celsius);
double kelvin_to_celsius(double kelvin);
void print_conversion_menu(void);

int main() {
    double temperature;
    int choice;
    
    printf("=== Temperature Converter ===\n");
    print_conversion_menu();
    
    printf("\nEnter your choice (1-6): ");
    scanf("%d", &choice);
    
    if (choice < 1 || choice > 6) {
        printf("Invalid choice!\n");
        return 1;
    }
    
    printf("Enter temperature: ");
    scanf("%lf", &temperature);
    
    printf("\n=== Conversion Results ===\n");
    
    switch (choice) {
        case 1: // Celsius to Fahrenheit
            printf("%.2f°C = %.2f°F\n", temperature, 
                   celsius_to_fahrenheit(temperature));
            break;
        case 2: // Fahrenheit to Celsius
            printf("%.2f°F = %.2f°C\n", temperature, 
                   fahrenheit_to_celsius(temperature));
            break;
        case 3: // Celsius to Kelvin
            printf("%.2f°C = %.2f K\n", temperature, 
                   celsius_to_kelvin(temperature));
            break;
        case 4: // Kelvin to Celsius
            printf("%.2f K = %.2f°C\n", temperature, 
                   kelvin_to_celsius(temperature));
            break;
        case 5: // Fahrenheit to Kelvin
            printf("%.2f°F = %.2f K\n", temperature, 
                   celsius_to_kelvin(fahrenheit_to_celsius(temperature)));
            break;
        case 6: // Kelvin to Fahrenheit
            printf("%.2f K = %.2f°F\n", temperature, 
                   celsius_to_fahrenheit(kelvin_to_celsius(temperature)));
            break;
    }
    
    return 0;
}

// Function definitions
void print_conversion_menu(void) {
    printf("\nConversion Options:\n");
    printf("1. Celsius to Fahrenheit\n");
    printf("2. Fahrenheit to Celsius\n");
    printf("3. Celsius to Kelvin\n");
    printf("4. Kelvin to Celsius\n");
    printf("5. Fahrenheit to Kelvin\n");
    printf("6. Kelvin to Fahrenheit\n");
}

double celsius_to_fahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

double fahrenheit_to_celsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

double celsius_to_kelvin(double celsius) {
    return celsius + 273.15;
}

double kelvin_to_celsius(double kelvin) {
    return kelvin - 273.15;
}
