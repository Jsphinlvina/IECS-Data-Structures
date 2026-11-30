public class SemesterReport {
    public static void main(String[] args) {
        final double PASSING_SCORE = 60.0;

        String rawName = "  Amy Chen  ";
        String studentId = "S2026001";
        int[] scores = {85, 92, -1, 78, 101, 88};

        String studentName = rawName.trim();
        int total = 0;
        int validCount = 0;
        int highest = Integer.MIN_VALUE;
        int lowest = Integer.MAX_VALUE;

        for (int score : scores) {
            // Skip invalid scores (outside the inclusive range 0–100).
            if (score < 0 || score > 100) {
                continue;
            }

            // Update total, count, highest, and lowest.
            total += score;
            validCount++;
            if (score > highest) {
                highest = score;
            }
            if (score < lowest) {
                lowest = score;
            }
        }

        if (validCount == 0) {
            System.out.println("No valid scores are available.");
            return;
        }

        double average = (double) total / validCount;   // floating-point division
        String result = average >= PASSING_SCORE ? "Pass" : "Fail";

        String report = String.format(
                "Student: %s | ID: %s | Valid subjects: %d | Total: %d | "
                        + "Average: %.2f | Highest: %d | Lowest: %d | Result: %s",
                studentName, studentId, validCount, total,
                average, highest, lowest, result);

        System.out.println(report);
    }
}