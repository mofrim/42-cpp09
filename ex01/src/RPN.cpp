/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:46:49 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/05 17:46:19 by fmaurer          ###   ########.fr       */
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

// @brief parses the string and does a little more syntax checking.
// @param the string from command line
//
// after parsing the top of the stack will be the left-most token. this
// cannot be a operator because it would lack operands to operate on.
bool RPN::parseStr(const std::string& str)
{
  if (_rpnParser(str) == KO)
    return KO;

  if (_rpnStack.size() >= 1 && _rpnStack.top().type != NUM)
    return KO;

  return OK;
}

bool RPN::printResult()
{
  int res;
  try {
    res = _rpnCalc();
  } catch (const std::runtime_error& e) {
    return KO;
  }
  std::cout << res << std::endl;
  return OK;
}

// @brief parses a rpn-string
// @description parses the tokens from cmdline. will fail invalid symbols are
// used. also does a little syntax-checking in the end: the number of
// number-tokens must always be one more than the number of operators because
// every operator is binary.
// @return a boolean value true, if parsing went fine, false if not.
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

// @brief the main calculation logic is implemented in here
// @decription
// @throws std::runtime_error if we have a syntactically malformed cmdline like
// "1 + 2" or in the single semantically wrong case possible: div by zero.
// @return int result
//
// TODO: The Algorithm explained...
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
      if (nums.size() < 2)
        throw std::runtime_error("invalid cmdline");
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
        if (b == 0) {
          std::cout << "Division by zero" << std::endl;
          throw std::runtime_error("division by zero");
        }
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
