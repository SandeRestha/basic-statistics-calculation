import collections

class StatisticsCalculator:
    def __init__(self, data):
        self.data = list(data)  # Store a copy of the data

    def calculate_mean(self):
        return sum(self.data) / len(self.data)

    def calculate_median(self):
        sorted_data = sorted(self.data)
        size = len(sorted_data)
        if size % 2 == 1:
            return sorted_data[size // 2]
        else:
            mid1 = sorted_data[size // 2 - 1]
            mid2 = sorted_data[size // 2]
            return (mid1 + mid2) / 2.0

    def calculate_mode(self):
        # Use collections.Counter for an efficient frequency map
        count = collections.Counter(self.data)
        max_count = max(count.values())
        return [key for key, value in count.items() if value == max_count]

if __name__ == "__main__":
    # Example usage
    data = [1, 2, 3, 4, 4, 5, 5, 5, 6, 6]
    calculator = StatisticsCalculator(data)
    
    print(f"Mean: {calculator.calculate_mean():.2f}")
    print(f"Median: {calculator.calculate_median():.2f}")
    print(f"Mode(s): {calculator.calculate_mode()}")