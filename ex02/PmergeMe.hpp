/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:03 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/09 14:44:26 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <ctime>
#include <deque>
#include <vector>

#define KO false
#define OK true

typedef enum { VEC, DEQ } e_contiTypes;

class PmergeMe {
  private:
    size_t  _size;
    char  **_args;
    clock_t _startClock;
    clock_t _endClock;
    float   _timeVec;
    float   _timeDeq;

    std::vector<unsigned int> _vecNums;
    std::deque<unsigned int>  _deqNums;

    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);

    bool _isPosInt(char *nstr);

    // using a template here, bc subjects demands us to track timing per
    // container for data-management + sorting. so i nee to have 2 seperate
    // functions doing the same thing for each container type, deque & vec.
    template <typename T>
    bool _parseValidateInput(T& conti);

  public:
    PmergeMe(int ac, char **av);
    ~PmergeMe();

    void printBefore() const;
    void printAfter() const;
    void printTime(e_contiTypes conti) const;

    bool mergeInsertSort();
};

#include "PmergeMe.tpp"
