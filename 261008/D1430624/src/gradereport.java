public class gradereport {
    public static void main(String[] args) {
        int score = 90;
        char grade;

        if (score < 0 || score > 100) {
            System.out.println("Invalid score");
            return;
        }

        if(score >= 90){
            grade = 'A';
        } else if(score >= 80){
            grade = 'B';
        } else if (score >= 70){
            grade = 'C';
        } else if (score >= 60){
            grade = 'D';
        } else {
            grade = 'F';
        }

        String result = score >= 60 ? "Pass" : "Fail";

        switch (grade){
            case 'A' :
                System.out.println("Excelent");
                break;
            case 'B' :
                System.out.println("Very Good");
                break;
            case 'C' :
                System.out.println("Keep it up");
                break;
            case 'D' :
                System.out.println("Please concentrate");
                break;
            case 'F' :
                System.out.println("Unknown Score");
                break;
        }

        System.out.println("Grade: " + grade);
        System.out.println("Result: " + result);
    }
}
