#ifndef _solver_h
#define _solver_h

#include<vector>
#include<cstdint>

namespace FastSubsetSum 
{
	//TODO: API explanation

	bool solve(std::vector<int>& nums, int target);
	bool subsetSum_HybridHeuristic(std::vector<int>& sortedList, int target, int start, int end);
	bool subsetSumDP(const std::vector<int>& nums, int target, int start, int end);
	bool subsetSum_HybridMITM(std::vector<int>& sortedList, int target, int start, int end);
	bool subsetSumHeuristic(std::vector<int>& sortedList, int target, int start, int end);

}

#endif