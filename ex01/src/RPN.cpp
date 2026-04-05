/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:46:49 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/05 00:11:15 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

#include <iostream>

// --------------------------------=[ OCF ]=-------------------------------- //

RPN::RPN()
{}

RPN::RPN(const RPN& other)
{
  (void)other;
}

RPN& RPN::operator=(const RPN& other)
{
  (void)other;
  return (*this);
}

RPN::~RPN()
{}

// ------------------------------=[ methods ]=------------------------------ //

bool RPN::parseStr(const std::string& str)
{
  if (_rpnParser(str) == KO)
    return KO;

  if (_rpnStack.size() >= 1 && _rpnStack.top().type != NUM)
    return KO;

  return OK;
}

void RPN::printResult()
{
  int res = _rpnCalc();
  std::cout << res << std::endl;
}

bool RPN::_rpnParser(const std::string& str)
{
  size_t numCount = 0, opCount = 0;

  std::string::const_reverse_iterator it = str.rbegin();
  while (it != str.rend()) {
    if (isspace(*it)) {
      it++;
      continue;
    }
    if (isdigit(*it)) {
      numCount++;
      _rpnStack.push((t_rpnItem){NUM, *it - '0'});
    }
    else if (!isdigit(*it)) {
      if (!_isValidOpChar(*it))
        return KO;
      opCount++;
      switch (*it) {
      case '+':
        _rpnStack.push((t_rpnItem){OP_PLUS, '+'});
        break;
      case '-':
        _rpnStack.push((t_rpnItem){OP_MINUS, '-'});
        break;
      case '*':
        _rpnStack.push((t_rpnItem){OP_MULT, '*'});
        break;
      case '/':
        _rpnStack.push((t_rpnItem){OP_DIV, '/'});
        break;
      }
    }
    it++;
  }

  // not actually parsing anymore, rather a first nice and easy syntactical
  // check
  if (numCount != opCount + 1)
    return KO;

  return OK;
}

bool RPN::_isValidOpChar(char c)
{
  if (c == '+' || c == '-' || c == '*' || c == '/')
    return true;
  return false;
}

int RPN::_rpnCalc()
{
  std::stack<int>        nums;
  std::stack<e_rpnToken> ops;

  while (!_rpnStack.empty()) {
    if (_rpnStack.top().type == NUM) {
      nums.push(_rpnStack.top().value);
      _rpnStack.pop();
    }
    else {
      // TODO: handle error nicely, "1 + 2" case. smells like exception
      if (nums.size() < 2)
        return -42;
      int b = nums.top();
      nums.pop();
      int a = nums.top();
      nums.pop();
      switch (_rpnStack.top().type) {
      case OP_PLUS:
        nums.push(a + b);
        break;
      case OP_MINUS:
        nums.push(a - b);
        break;
      case OP_MULT:
        nums.push(a * b);
        break;
      case OP_DIV:
        nums.push(a / b);
        break;
      case NUM:
        break;
      }
      _rpnStack.pop();
    }
  }
  return nums.top();
}

// int RPN::_rpnCalc()
// {
//   std::stack<int>        nums;
//   std::stack<e_rpnToken> ops;
//
//   while (!_rpnStack.empty()) {
//     if (_rpnStack.top().type == NUM) {
//       nums.push(_rpnStack.top().value);
//       _rpnStack.pop();
//     }
//     else {
//       ops.push(_rpnStack.top().type);
//       _rpnStack.pop();
//     }
//   }
//   while (nums.size() > 1 && ops.size() > 0) {
//     int b = nums.top();
//     nums.pop();
//     int a = nums.top();
//     nums.pop();
//     switch (ops.top()) {
//     case OP_PLUS:
//       nums.push(a + b);
//       break;
//     case OP_MINUS:
//       nums.push(a - b);
//       break;
//     case OP_MULT:
//       nums.push(a * b);
//       break;
//     case OP_DIV:
//       nums.push(a / b);
//       break;
//     case NUM:
//       break;
//     }
//   }
//   return nums.top();
// }
