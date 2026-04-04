/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InFile.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 08:58:04 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 10:42:40 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

// The only purpose of this class is to have a File object that carries along
// the filename which fstream sadly doesn't.
// It comes with a little caveat, that actually also exists for bare fstream
// objects: we always have to check if the file is still "good" before we do
// something with it.

#include <fstream>
#include <string>

class InFile {
  private:
    std::string  _fname;
    std::fstream _file;

    // will not use this
    InFile& operator=(const InFile& other);

  public:
    InFile();
    InFile(const InFile& other);
    ~InFile();
    InFile(const char *fname);

    const std::string& getFname() const;
    std::fstream&      getFile();
    bool               setFile(const std::string& fname);

    bool good() const;
};
