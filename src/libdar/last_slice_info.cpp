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

#include "../my_config.h"
#include "last_slice_info.hpp"

using namespace std;

namespace libdar
{
    void last_slice_info::read(generic_file & f)
    {
	char tmp;

	if(f.read(&tmp , 1) == 1)
	{
	    switch(tmp)
	    {
	    case 1:
		try
		{
		    byte_size.read(f);
		    slice_num.read(f);
		}
		catch(Egeneric & e)
		{
		    e.prepend_message(gettext("Error while reading last slice information"));
		    throw;
		}
		break;
	    default:
		throw Erange(gettext("Unsupported format version for last slice information structure"));
	    }
	}
	else
	    throw Erange(gettext("Missing data to read last slice information"));
    }

    void last_slice_info::write(generic_file & f) const
    {
	f.write(&FORMAT_VERSION, 1);
	byte_size.dump(f);
	slice_num.dump(f);
    }


} // end of namespace
