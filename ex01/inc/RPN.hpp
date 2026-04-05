/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:46:16 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 22:35:27 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stack>
#include <string>

#define OK true
#define KO false

class RPN {
  private:
    // don't need them, don't want them
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);

    typedef enum {
      P_START,
      P_READ_NUM,
      P_READ_OP,
      P_READ_SPACE
    } e_rpnParserState;

    typedef enum { NUM, OP_PLUS, OP_MINUS, OP_MULT, OP_DIV } e_rpnToken;

    typedef struct s_rpnItem {
        e_rpnToken type;
        char       value;
    } t_rpnItem;

    std::stack<t_rpnItem> _rpnStack;

    bool _rpnParser(const std::string& str);
    bool _isValidOpChar(char c);
    int  _rpnCalc();

  public:
    RPN();
    ~RPN();

    bool parseStr(const std::string& str);
    void printResult();
};
