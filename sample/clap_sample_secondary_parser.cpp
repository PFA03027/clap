/**
 * @file clap_sample_secondary_parser.cpp
 * @author Teruaki Ata (PFA03027@nifty.com)
 * @brief Sample code for Command Line Arguments Parser（clap.hpp）with secondary parser
 * @version 0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026, Teruaki Ata (PFA03027@nifty.com)
 *
 * This sample explains how to use the secondary parser feature of the Command Line Arguments Parser (clap.hpp) for below type command line style.
 * ```shell
 * main_program [main_program_options] sub_command [sub_command_options] [sub_command_positional_arguments]
 * ```
 */

#include <iostream>
#include <string>

#include "clap.hpp"

int main( int argc, char* argv[] )
{
	clap::parser help_parser( "clap_sample_secondary_parser", "Sample code for Command Line Arguments Parser（clap.hpp）with secondary parser" );
	help_parser.add_option( 'h', "help", "Show this help message" );

	clap::parser global_parser( "clap_sample_secondary_parser", "Sample code for Command Line Arguments Parser（clap.hpp）with secondary parser" );
	global_parser.add_option( 'v', "version", "Show version information" );
	global_parser.add_option( 'o', "output", "Output file name" );
	global_parser.add_positional_argument( "command", "Sub-command XXX, YYY, ZZZ", clap::argument_attribute::required );
	global_parser.add_positional_argument( "command specific options", "command specific options", clap::argument_attribute::optional );

	clap::parser sub_command_parser( "sub_command", "Sub-command parser" );
	sub_command_parser.add_option( '\0', "force", "force operation" );
	sub_command_parser.add_option( 'r', "", "recursive operation" );
	sub_command_parser.add_positional_argument( "dir", "Directory name", clap::argument_attribute::required );

	try {
		help_parser.parse( argc, argv, false );
	} catch ( ... ) {
		// If the help option is specified, we don't need to parse the rest of the arguments.
	}
	if ( help_parser.option( 'h' ).has_value() ) {
		std::cerr << global_parser.command_description() << std::endl;
		std::cerr << std::endl;
		std::cerr << "Usage: " << help_parser.make_command_line_style_message() << std::endl;
		std::cerr << "Usage: " << global_parser.make_command_line_style_message() << std::endl;
		std::cerr << " Options:";
		std::cerr << help_parser.make_arguments_help_message() << std::endl;
		std::cerr << global_parser.make_arguments_help_message() << std::endl;

		std::cerr << std::endl;
		std::cerr << "Sub-command XXX, YYY, ZZZ help:" << std::endl;
		std::cerr << " Sub-command Options:";
		std::cerr << sub_command_parser.make_arguments_help_message() << std::endl;
		return 0;
	}

	size_t first_positional_index = 0;
	try {
		first_positional_index = global_parser.parse( argc, argv );
	} catch ( const std::exception& e ) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	if ( global_parser.parsed_positional_arguments().empty() ) {
		std::cerr << "No sub-command specified" << std::endl;
		return 1;
	}

	std::string_view sub_command = *( global_parser.positional_argument( "command" ).value() );
	if ( sub_command != "XXX" && sub_command != "YYY" && sub_command != "ZZZ" ) {
		std::cerr << "Unknown sub-command: " << sub_command << std::endl;
		return 1;
	}

	try {
		first_positional_index = sub_command_parser.parse( argc - static_cast<int>( first_positional_index ), argv + first_positional_index );
	} catch ( const std::exception& e ) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	std::cout << "program name: " << global_parser.current_command_name() << std::endl;
	if ( global_parser.option( 'v' ).has_value() ) {
		std::cout << global_parser.option( 'v' ).short_name() << " is set: " << ( *( global_parser.option( 'v' ).value() ) ) << std::endl;
	} else {
		std::cout << global_parser.option( 'v' ).short_name() << " is not set" << std::endl;
	}

	if ( global_parser.option( 'o' ).has_value() ) {
		std::cout << global_parser.option( 'o' ).short_name() << " is set: " << ( *( global_parser.option( 'o' ).value() ) ) << std::endl;
	} else {
		std::cout << global_parser.option( 'o' ).short_name() << " is not set" << std::endl;
	}

	if ( global_parser.positional_argument( "command" ).has_value() ) {
		std::cout << global_parser.positional_argument( "command" ).name() << " is set: " << ( *( global_parser.positional_argument( "command" ).value() ) ) << std::endl;
	} else {
		std::cout << global_parser.positional_argument( "command" ).name() << " is not set" << std::endl;
	}

	std::cout << "sub-command name: " << sub_command_parser.command_name() << std::endl;
	if ( sub_command_parser.option( "force" ).has_value() ) {
		std::cout << sub_command_parser.option( "force" ).long_name() << " is set" << std::endl;
	} else {
		std::cout << sub_command_parser.option( "force" ).long_name() << " is not set" << std::endl;
	}
	if ( sub_command_parser.option( 'r' ).has_value() ) {
		std::cout << sub_command_parser.option( 'r' ).short_name() << " is set" << std::endl;
	} else {
		std::cout << sub_command_parser.option( 'r' ).short_name() << " is not set" << std::endl;
	}
	if ( sub_command_parser.positional_argument( "dir" ).has_value() ) {
		std::cout << sub_command_parser.positional_argument( "dir" ).name() << " is set: " << ( *( sub_command_parser.positional_argument( "dir" ).value() ) ) << std::endl;
	} else {
		std::cout << sub_command_parser.positional_argument( "dir" ).name() << " is not set" << std::endl;
	}

	return 0;
}
