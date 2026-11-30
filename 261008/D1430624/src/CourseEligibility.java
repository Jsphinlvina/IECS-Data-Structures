public class CourseEligibility {
    public static void main(String[] args) {
        int score = 90;
        double attendanceRate = 90.0;
        boolean isEnrolled = false;

        boolean isScoreValid = score >= 0 && score <= 100;
        boolean meetsScoreRequirement = score >=80;
        boolean meetsAttendanceRequirement = attendanceRate >= 75.0;
        boolean isEligible = isEnrolled && meetsScoreRequirement && meetsAttendanceRequirement && isEnrolled;
        boolean isRejected = !isEligible;

        System.out.println("Score is valid: " + isScoreValid);
        System.out.println("Eligible: " + isEligible);
        System.out.println("Rejected: " + isRejected);
    }
}
