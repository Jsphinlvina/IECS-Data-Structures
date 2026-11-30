import java.util.Scanner;

public class GradeCalculator {
   public static void main(String[] args) {
      Scanner scanner = new Scanner(System.in);
      
         System.out.print("Enter the student's full name: ");
         String studentName = scanner.nextLine();
      
         System.out.print("Enter the score: ");
         int score = scanner.nextInt();
         
      
         if (score < 0 || score > 100) {
            System.out.println("Invalid score.");
         } else {
            char grade;
         
            if (score >= 90) {
                  grade = 'A';
            } else if (score >= 80) {
                  grade = 'B';
            } else if (score >= 70) {
                  grade = 'C';
            } else if (score >= 60) {
                  grade = 'D';
            } else {
                  grade = 'F';
            }
         
            System.out.println("Student: " + studentName);
            System.out.println("Grade: " + grade);
         
            if (grade != 'F') {
                  System.out.println("Result: Pass");
            } else {
                  System.out.println("Result: Fail");
            }
         }
      
         scanner.close();
      }
}
