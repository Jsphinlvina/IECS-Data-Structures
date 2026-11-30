import java.util.Scanner;

public class NumberClassifier {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        System.out.print("Enter an integer: ");
        int number = scanner.nextInt();

        if (number > 0){
            System.out.println("The number is positive.");
        } else if(number < 0){
            System.out.println("The number is negative.");
        } else {
            System.out.println("The number is zero.");
        }

        if(number % 2 == 1){
            System.out.println("The number is odd.");
        } else {
            System.out.println("The number is even.");
        }
        scanner.close();
    }
}