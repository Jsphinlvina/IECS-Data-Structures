import java.util.Scanner;

public class ScoreAverage {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        int total = 0;
        int validCount = 0;

        while (true) {
            System.out.print("Enter a score (or -1 to finish): ");
            int score = scanner.nextInt();

            if(score == -1){
                break;
            }
            if (score > 100 || score < 0){
                System.out.println("Invalid score");
                continue;
            }
            total += score;
            validCount++;
        }

        if (validCount == 0) {
            System.out.println("No valid scores were entered.");
        } else {
            double average = (double) total / validCount;
            System.out.println("Valid scores: " + validCount);
            System.out.println("Average: " + average);
        }

        scanner.close();
    }
}