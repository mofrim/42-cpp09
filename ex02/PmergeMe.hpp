/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:03 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/15 15:25:37 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <ctime>
#include <deque>
#include <vector>

#define KO false
#define OK true

// as we are still hand-writing our code here, better keep it short.
typedef unsigned int u32;

typedef enum { VEC, DEQ } e_contiTypes;

class PmergeMe {
  private:
    size_t  _size;
    char  **_args;
    clock_t _startClock;
    clock_t _endClock;
    float   _timeVec;
    float   _timeDeq;

    long _compCounter;

    // the less-than function with comparison counting included
    template <typename T>
    bool _lessThan(const T& a, const T& b);

    std::vector<u32> _vecNums;
    std::deque<u32>  _deqNums;

    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);

    bool _isPosInt(char *nstr);

    // using a template here, bc subjects demands us to track timing per
    // container for data-management + sorting. so i nee to have 2 seperate
    // functions doing the same thing for each container type, deque & vec.
    template <typename T>
    bool _parseValidateInput(T& conti);

    // the main algorithmic functions
    u32  _jakobsthal(const u32& num) const;
    void _pairSwap(
        const size_t& i, const size_t& pairDist, std::vector<u32>& vec);
    std::vector<size_t> _getQueueIndices(
        size_t maxIdx, size_t pairSize, size_t elemSize);
    void _binaryInsert(std::vector<u32>& vec,
        size_t                           idx,
        size_t                           mainIdx,
        std::vector<u32>&                mc,
        size_t                           elemSize,
        bool                             first);
    void _fordJohnson(u32 depth, std::vector<u32>& vec);

  public:
    PmergeMe(int ac, char **av);
    ~PmergeMe();

    void printBefore() const;
    void printAfter() const;
    void printTime(e_contiTypes conti) const;
    void printCompCounter() const;
    void printJakobsthal(const u32& k) const;

    bool mergeInsertSort();
};

#include "PmergeMe-Utils.tpp"
