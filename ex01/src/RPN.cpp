/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:46:49 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 13:03:14 by fmaurer          ###   ########.fr       */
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
//
// @description parses the tokens from cmdline. will fail if invalid symbols are
// used. also does a little syntax-checking in the end: the number of
// number-tokens must always be one more than the number of operators because
// every operator is binary!
// Reads the string from the end and pushes found tokens to the stack. This
// makes the leftmost tokens end up on the top of stack.
//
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

// the operations we support here
bool RPN::_isValidOpChar(char c)
{
  if (c == '+' || c == '-' || c == '*' || c == '/')
    return true;
  return false;
}

// @brief the main calculation logic is implemented in here
// @throws std::runtime_error if we have a syntactically malformed cmdline like
// "1 + 2" or in the single semantically wrong case possible: div by zero.
// @return int result
//
// Explanation for the Algorithm:
//
// This is where std::stack is really shining! We take numbers from the top
// of the _rpnStack until we reach the first op. if there have not been at
// least 2 numbers the op can act on (they are all binary ops!) something is
// fishy and we error out.
// If everything is fine we take the last to numbers and the first op we
// encoutered and let this op act on those numbers. the result is then pushed
// back to the top of the nums-stack.
//
// That's it.
//
// Because we ensured in earlier steps that there are enough ops to consume all
// numbers we will always end up with an empty _rpnStack.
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
