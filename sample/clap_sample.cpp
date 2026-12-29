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
	parser.add_option( 'o', "output", "Output file name", clap::value_attribute::required, clap::argument_attribute::required );
	parser.add_positional_argument( "input", "Input file name", clap::argument_attribute::required );

	try {
		parser.parse( argc, argv );
	} catch ( const std::exception& e ) {
		std::cerr << e.what() << std::endl;
		std::cerr << parser.make_help_message() << std::endl;
		return 1;
	}

	std::cout << "program name: " << parser.current_command_name() << std::endl;
	if ( parser.option( 'h' ).has_value() ) {
		std::cout << parser.option( 'h' ).short_name() << " is set: " << ( *( parser.option( 'h' ).value() ) ) << std::endl;
	} else {
		std::cout << parser.option( 'h' ).short_name() << " is not set" << std::endl;
	}

	if ( parser.option( 'v' ).has_value() ) {
		std::cout << parser.option( 'v' ).short_name() << " is set: " << ( *( parser.option( 'v' ).value() ) ) << std::endl;
	} else {
		std::cout << parser.option( 'v' ).short_name() << " is not set" << std::endl;
	}

	if ( parser.option( 'o' ).has_value() ) {
		std::cout << parser.option( 'o' ).short_name() << " is set: " << ( *( parser.option( 'o' ).value() ) ) << std::endl;
	} else {
		std::cout << parser.option( 'o' ).short_name() << " is not set" << std::endl;
	}

	if ( parser.positional_argument( "input" ).has_value() ) {
		std::cout << parser.positional_argument( "input" ).name() << " is set: " << ( *( parser.positional_argument( "input" ).value() ) ) << std::endl;
	} else {
		std::cout << parser.positional_argument( "input" ).name() << " is not set" << std::endl;
	}

	return 0;
}