import java.util.Scanner;

public class PrimeNumberChecker {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        char choice;

        do {
            System.out.print("Enter an integer: ");
            int number = scanner.nextInt();
            boolean isPrime = true;

            if (number < 2) {
                isPrime = false;
            } else {
                for (int divisor = 2; divisor < number; divisor++) {
                    if (number % divisor == 0) {
                        isPrime = false;
                        break;
                    }
                }
            }

            if (isPrime) {
                System.out.println(number + " is prime.");
            } else {
                System.out.println(number + " is not prime.");
            }

            System.out.print("Check another number? (y/n): ");
            choice = scanner.next().charAt(0);

        } while (choice == 'y' || choice == 'Y');

        System.out.println("Program finished.");
        scanner.close();
    }
}