/*********************************************************************/
// dar - disk archive - a backup/restoration program
// Copyright (C) 2002-2026 Denis Corbin
//
// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program; if not, write to the Free Software
// Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//
// to contact the author, see the AUTHOR file
/*********************************************************************/

    /// \file last_slice_info.hpp
    /// \brief object describing the last slice of an archive
    /// \ingroup Private


#ifndef LAST_SLICE_INFO_HPP
#define LAST_SLICE_INFO_HPP

#include <string>
#include <set>

#include "../my_config.h"
#include "infinint.hpp"
#include "generic_file.hpp"

namespace libdar
{
	/// \addtogroup Private
	/// @{

    class last_slice_info
    {
    public:
	last_slice_info() { clear(); };
	last_slice_info(const last_slice_info & ref) = default;
	last_slice_info(last_slice_info && ref) noexcept = default;
	last_slice_info & operator = (const last_slice_info & ref) = default;
	last_slice_info & operator = (last_slice_info && ref) noexcept = default;
	~last_slice_info() = default;

	void read(generic_file & f);
	void write(generic_file & f) const;
	void clear() { byte_size = slice_num = 0; };


	    // settings

	void set_byte_size(const infinint & val) { byte_size = val; };
	void set_slice_num(const infinint & val) { slice_num = val; };

	    // gettings

	const infinint & get_byte_size() const { return byte_size; };
	const infinint & get_slice_num() const { return slice_num; };

    private:
	infinint byte_size; ///< total size (including slice header) of the last slice
	infinint slice_num; ///< number of the last slice

	    /// making use of a simple format version while there is very little chances
	    /// it may be needed in the future
	static constexpr const char FORMAT_VERSION = 1;
    };

	/// @}

} // end of namespace

#endif
