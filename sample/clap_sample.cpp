/**
 * @file clap_sample.cpp
 * @author Teruaki Ata (PFA03027@nifty.com)
 * @brief Sample code for Command Line Arguments Parser（clap.hpp）
 * @version 0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026, Teruaki Ata (PFA03027@nifty.com)
 *
 */

#include <iostream>
#include <string>

#include "clap.hpp"

int main( int argc, char* argv[] )
{
	clap::parser parser( "clap_sample", "Sample code for Command Line Arguments Parser（clap.hpp）" );
	parser.add_option( 'h', "help", "Show this help message" );
	parser.add_option( 'v', "version", "Show version information" );
	parser.add_option( 'o', "output", "Output file name" );
	parser.add_positional_argument( "input", "Input file name", clap::argument_attribute::required );

#if 0
	try {
		parser.parse( argc, argv );
	} catch ( const std::exception& e ) {
		std::cerr << e.what() << std::endl;
		std::cerr << parser.make_help_message() << std::endl;
		return 1;
	}
#else
	std::cerr << parser.make_help_message() << std::endl;
#endif

	return 0;
}