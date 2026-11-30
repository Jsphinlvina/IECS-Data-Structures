import java.util.Scanner;

public class MultiplicationTable {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        System.out.print("Enter the base number: ");
        int base = scanner.nextInt();

        System.out.print("Enter the table size: ");
        int size = scanner.nextInt();

        if (size < 0) {
            System.out.println("The table size must be positive.");
        } else {
            for (int i = 1; i <= size; i++){
                System.out.println(base + " x " +  i + " = " + base*i);
            }
            // TODO: Use a for loop from 1 through size.
            // Print: base + " x " + multiplier + " = " + product
        }

        scanner.close();
    }
}