#include "solver.h"
#include <algorithm>								//Only the algorithm std::sort is used.
using namespace std;

const int TARGET_THRESHOLD = 10000;

int GCD(int x, int y)
{
	if (x == 0)
		return y;
	if (y == 0)
		return x;
	if (x > y)
	{
		int temp = x;
		x = y;
		y = temp;
	}
	if (y % x == 0)
		return x;
	return GCD(x, y % x);
}

namespace FastSubsetSum {

	bool subsetSumDP(const vector<int>& nums, int target, int start, int end)
	{
		if (target == 0)
			return true;
		if (start > end)
			return false;

		//Must ensure that nums[start] is greater than 0.
		int gcd = nums[start];
		for (int i = start; i <= end; i++)
		{
			gcd = GCD(gcd, nums[i]);
			if (gcd == 1)
				break;
		}
		int gcd_t = GCD(gcd, target);
		if (gcd > gcd_t)
			return false;

		vector<int>dp(target / gcd_t + 1, 0);
		dp[0] = 1;

		for (int i = start; i <= end; i++)
		{
			if (nums[i] == target)
				return true;
			if (nums[i] < target)
			{
				int val = nums[i] / gcd_t;
				for (int k = target / gcd_t; k >= val; k--)
				{
					if (dp[k - val] == 1)
						dp[k] = 1;
				}
				if (dp[target / gcd_t] == 1)
					return true;
			}
		}
		return false;
	}

	//sortedList should be passed in the vector list, sorted in main.
	bool subsetSum_HybridHeuristic(vector<int>& sortedList, int target, int start, int end)
	{
		//Base case
		if (target == 0)
			return true;							//Here the subset sum of a void set is defined as zero.
		if (sortedList.size() == 0)
			return false;
		if (start > end)
			return false;
		
		//Decision 1: If target is small enough, directly go to dp.
		if (target <= TARGET_THRESHOLD)
			return subsetSumDP(sortedList, target, start, end);

		//Decision 2: If target is big and n is not too big, yet not small enough for direct DFS
		int len = end - start + 1;
		if (target > TARGET_THRESHOLD && len > 15 && len <= 30)
			return subsetSum_HybridMITM(sortedList, target, start, end);
		

		//Decision 3: If target is big and n is small enough, use heuristic recursion till the end.
		if (target > TARGET_THRESHOLD && len <= 15)
			return subsetSumHeuristic(sortedList, target, start, end);
			
		//We now separate the vector into two halves.
		//mid is the separator between those larger than target/2 and those not.
		//Small numbers, for instance, are from range start to mid, inclusive.
		int mid = end;
		for (int i = start; i <= end; i++)
		{
			if (sortedList[i] > target / 2)
			{
				mid = i - 1;
				break;
			}
		}

		//Case 1: A single large number(larger than target/2) is selected.
		for (int i = mid + 1; i <= end; i++)
		{
			if (subsetSum_HybridHeuristic(sortedList, target - sortedList[i], start, mid))
				return true;
		}

		//Case 2: Only select elements in the smaller portion.
		//Compulsory condition: at least contains 3 elements.
		int len_small = mid - start + 1;
		if (len_small < 3)
			return false;

		//First calculate and record the prefix sums in the smaller part.
		int sum = 0;
		vector<int> smallSum;
		for (int i = start; i <= mid; i++)
		{
			sum += sortedList[i];
			smallSum.push_back(sum);
		}

		//Then iterate from backwards and make initial judgements.
		for (int k = mid; k >= start; k--)
		{
			int remainSum = 0;
			if (k - 1 >= start)
			{
				remainSum = smallSum[k - 1 - start];
			}

			if (remainSum == target - sortedList[k])
				return true;
			else if (remainSum < target - sortedList[k])
				return false;
			else
			{
				if (subsetSum_HybridHeuristic(sortedList, target - sortedList[k], start, k - 1))
					return true;
			}
		}
		return false;
	}

	//Deals with cases where the target is big and n is not too big, yet not small enough for direct DFS.
	bool subsetSum_HybridMITM(vector<int> &sortedList, int target, int start, int end)
	{
		if (target == 0)
			return true;

		//Generate sums
		int mid = (start + end) / 2;
		vector<int> sums;
		sums.reserve(100000);
		for (int i = mid; i < end; i++)
		{
			sums.push_back(sortedList[i]);
			//The size changes with each insertion!
			int current_size = sums.size();
			for (int j = 0; j < current_size; j++)
			{
				int new_sum = sums[j] + sortedList[i + 1];
				if (new_sum == target)
					return true;
				if (new_sum < target)
				{
					sums.push_back(sums[j] + sortedList[i + 1]);
				}
			}
		}
		sums.push_back(sortedList[end]);
		sums.push_back(0);

		for (int i = 0; i < sums.size(); i++)
		{
			if (subsetSum_HybridHeuristic(sortedList, target - sums[i], start, mid - 1))
				return true;
		}
		return false;
	}

	//Deals with cases where the target is big and len is small enough.
	bool subsetSumHeuristic(vector<int>& sortedList, int target, int start, int end)
	{
		if (target == 0)
			return true;
		if (start > end)
			return false;

		//No need to sort or prune the final set.
		//The rest is basically the same as Hybrid-Heuristic.
		int mid = end;
		for (int i = start; i <= end; i++)
		{
			if (sortedList[i] > target / 2)
			{
				mid = i - 1;
				break;
			}
		}

		for (int i = mid + 1; i <= end; i++)
		{
			if (subsetSumHeuristic(sortedList, target - sortedList[i], start, mid))
				return true;
		}

		int len_small = mid - start + 1;
		if (len_small < 3)
			return false;

		int sum = 0;
		vector<int> smallSum;
		for (int i = start; i <= mid; i++)
		{
			sum += sortedList[i];
			smallSum.push_back(sum);
		}

		for (int k = mid; k >= start; k--)
		{
			int remainSum = 0;
			if (k - 1 >= start)
			{
				remainSum = smallSum[k - 1 - start];
			}

			if (remainSum == target - sortedList[k])
				return true;
			else if (remainSum < target - sortedList[k])
				return false;
			else
			{
				if (subsetSumHeuristic(sortedList, target - sortedList[k], start, k - 1))
					return true;
			}
		}
		return false;
	}

	//The final router.
	bool solve(vector<int>& nums, int target)
	{
		if (target == 0)
			return true;
		vector<int> clean_nums = nums;
		sort(clean_nums.begin(), clean_nums.end());

		//Base judgement
		int n = clean_nums.size();
		if (n == 0)
			return target == 0;

		//Another base judgment using the greatest common divisor of all elements.
		int gcd = clean_nums[0];
		for (int i = 0; i <= n-1; i++)
		{
			gcd = GCD(gcd, clean_nums[i]);
			if (gcd == 1)
				break;
		}
		int gcd_t = GCD(gcd, target);
		if (gcd > gcd_t)
			return false;

		//Iterate over elements and prune
		int j = n-1;
		int i = 0;
		while (j >= 0 && clean_nums[j] > target)
			j--;
		while (i <= n-1 && clean_nums[i] == 0)
			i++;
		if (i > j)
			return false;
		if (clean_nums[j] == target)
			return true;

		int end = j;
		int start = i;

		int min_val = clean_nums[start];
		int max_val = clean_nums[end];
		int mid_val = clean_nums[(start+end)/2];

		//Branch 1: When target is small enough, dp is fastest.
		if (target <= TARGET_THRESHOLD)
			return subsetSumDP(clean_nums, target, start, end);

		//Branch 2: When target is big, and there are more bigger numbers than smaller ones.
		if (max_val > target / 2 && mid_val > target / 2)
			return subsetSum_HybridHeuristic(clean_nums, target, start, end);

		//Branch 3: When target is big, and most numbers are small.
		if (max_val <= target / 2) 
		{
			//If n is extremely big, pass it to Hybrid-Heuristic, which will assess whether to use dp or other algorithms.
			if (n > 45)
			{
				return subsetSum_HybridHeuristic(clean_nums, target, start, end);
			}
			//Otherwise, pass it to Hybrid-MITM, which rigorously divides the set in half.
			return subsetSum_HybridMITM(clean_nums, target, start, end);
		}

		//Default Branch: A more evenly distributed set with a large target.
		return subsetSum_HybridHeuristic(clean_nums, target, start, end);
	}
}
