/**
 * @file clap.hpp
 * @author PFA03027@nifty.com
 * @brief Command Line Arguments Parser
 * @version 0.1
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026, Teruaki Ata (PFA03027@nifty.com)
 *
 */

#ifndef COMMAND_LINE_ARGUMENTS_PARSER_HPP_
#define COMMAND_LINE_ARGUMENTS_PARSER_HPP_

#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace clap {

enum class argument_attribute {
	invalid  = 0,   //!< Invalid
	required = 1,   //!< an argument is required
	optional = 2,   //!< an argument is optional
};

enum class value_attribute {
	none     = 0,   //!< No value is required
	required = 1,   //!< A value is required
	optional = 2,   //!< A value is optional
};

class option_data_raw {
public:
	~option_data_raw()                                   = default;
	option_data_raw()                                    = delete;
	option_data_raw( const option_data_raw& )            = default;
	option_data_raw& operator=( const option_data_raw& ) = default;

	option_data_raw( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg, argument_attribute arg_attr_arg, value_attribute val_attr_arg )
	  : arg_attr_( arg_attr_arg )
	  , short_name_( short_name_arg )
	  , long_name_( long_name_arg )
	  , description_( description_arg )
	  , val_attr_( val_attr_arg )
	  , value_( std::nullopt )
	{
		if ( short_name_arg == '\0' && long_name_.empty() ) {
			throw std::invalid_argument( "At least one of short_name or long_name must be provided" );
		}
		if ( short_name_arg == '\0' ) {
			if ( long_name_.length() < 2 ) {
				throw std::invalid_argument( "long_name must be at least 2 characters long" );
			}
		} else {
			if ( ( '0' <= short_name_arg && short_name_arg <= '9' ) || ( 'A' <= short_name_arg && short_name_arg <= 'Z' ) || ( 'a' <= short_name_arg && short_name_arg <= 'z' ) ) {
			} else {
				throw std::invalid_argument( "short_name must be a letter(a-z or A-Z) or digit(0-9)" );
			}
		}
	}
	option_data_raw( char short_name_arg, std::string_view description_arg, argument_attribute arg_attr_arg, value_attribute val_attr_arg )
	  : option_data_raw( short_name_arg, "", description_arg, arg_attr_arg, val_attr_arg )
	{
	}
	option_data_raw( std::string_view long_name_arg, std::string_view description_arg, argument_attribute arg_attr_arg, value_attribute val_attr_arg )
	  : option_data_raw( '\0', long_name_arg, description_arg, arg_attr_arg, val_attr_arg )
	{
	}

	char short_name() const noexcept
	{
		return short_name_;
	}
	const std::string& long_name() const noexcept
	{
		return long_name_;
	}
	const std::string& description() const noexcept
	{
		return description_;
	}
	const argument_attribute arg_attr() const noexcept
	{
		return arg_attr_;
	}
	const value_attribute val_attr() const noexcept
	{
		return val_attr_;
	}

	bool has_value() const noexcept
	{
		return value_.has_value();
	}

	const std::optional<std::string>& value() const noexcept
	{
		return value_;
	}
	std::optional<std::string> value() noexcept
	{
		return value_;
	}

	bool try_set_value( std::string_view value_arg )
	{
		if ( value_.has_value() ) {
			return false;
		}
		value_ = std::string( value_arg );
		return true;
	}

	std::string command_line_representation() const
	{
		std::string representation;
		if ( short_name_ != '\0' ) {
			switch ( val_attr_ ) {
				case value_attribute::required: {
					representation = "-" + std::string( 1, short_name_ ) + "<value>";
				} break;
				case value_attribute::optional: {
					representation = "-" + std::string( 1, short_name_ ) + "[value]";
				} break;
				case value_attribute::none:
				default: {
					representation = "-" + std::string( 1, short_name_ );
				} break;
			}
		} else if ( !long_name_.empty() ) {
			switch ( val_attr_ ) {
				case value_attribute::required: {
					representation = "--" + long_name_ + "=<value>";
				} break;
				case value_attribute::optional: {
					representation = "--" + long_name_ + "[=<value>]";
				} break;
				case value_attribute::none:
				default: {
					representation = "--" + long_name_;
				} break;
			}
		} else {
			throw std::logic_error( "Invalid option_data_raw: both short_name and long_name are empty" );
		}
		switch ( arg_attr_ ) {
			case argument_attribute::required: {
				// Do nothing
			} break;
			case argument_attribute::optional: {
				representation = "[" + representation + "]";
			} break;
			case argument_attribute::invalid:
			default: {
				std::logic_error( "Invalid argument_attribute" );
			} break;
		}
		return representation;
	}

	std::string help_message() const
	{
		std::string message = "\t";
		if ( short_name_ != '\0' ) {
			switch ( val_attr_ ) {
				case value_attribute::required: {
					message += "-" + std::string( 1, short_name_ ) + "<value>";
				} break;
				case value_attribute::optional: {
					message += "-" + std::string( 1, short_name_ ) + "[value]";
				} break;
				case value_attribute::none:
				default: {
					message += "-" + std::string( 1, short_name_ );
				} break;
			}
			if ( !long_name_.empty() ) {
				message += "\n\t";
			}
		}
		if ( !long_name_.empty() ) {
			switch ( val_attr_ ) {
				case value_attribute::required: {
					message += "--" + long_name_ + "=<value>";
				} break;
				case value_attribute::optional: {
					message += "--" + long_name_ + "[=<value>]";
				} break;
				case value_attribute::none:
				default: {
					message += "--" + long_name_;
				} break;
			}
		}
		message += "\n\t\t" + description_;
		return message;
	}

private:
	argument_attribute         arg_attr_;
	char                       short_name_;
	std::string                long_name_;
	std::string                description_;
	value_attribute            val_attr_;
	std::optional<std::string> value_;
};

class positional_argument_data_raw {
public:
	~positional_argument_data_raw()                                                = default;
	positional_argument_data_raw()                                                 = delete;
	positional_argument_data_raw( const positional_argument_data_raw& )            = default;
	positional_argument_data_raw& operator=( const positional_argument_data_raw& ) = default;

	positional_argument_data_raw( std::string_view name_arg, std::string_view description_arg, argument_attribute arg_attr_arg )
	  : arg_attr_( arg_attr_arg )
	  , name_( name_arg )
	  , description_( description_arg )
	  , value_( std::nullopt )
	{
		if ( name_.empty() ) {
			throw std::invalid_argument( "name must be provided" );
		}
		if ( arg_attr_ == argument_attribute::invalid ) {
			throw std::invalid_argument( "arg_attr must be required or optional" );
		}
	}

	const std::string& name() const noexcept
	{
		return name_;
	}
	const std::string& description() const noexcept
	{
		return description_;
	}
	std::string name() noexcept
	{
		return name_;
	}
	std::string description() noexcept
	{
		return description_;
	}

	bool has_value() const noexcept
	{
		return value_.has_value();
	}

	const std::optional<std::string>& value() const noexcept
	{
		return value_;
	}
	std::optional<std::string> value() noexcept
	{
		return value_;
	}

	std::string command_line_representation() const
	{
		switch ( arg_attr_ ) {
			case argument_attribute::required: {
				return "<" + name_ + ">";
			} break;
			case argument_attribute::optional: {
				return "[" + name_ + "]";
			} break;
			case argument_attribute::invalid:
			default: {
				throw std::logic_error( "Invalid argument_attribute" );
			} break;
		}
	}

	std::string help_message() const
	{
		std::string message = "\t";
		switch ( arg_attr_ ) {
			case argument_attribute::required: {
				message += "<" + name_ + ">";
			} break;
			case argument_attribute::optional: {
				message += "[" + name_ + "]";
			} break;
			case argument_attribute::invalid:
			default: {
				throw std::logic_error( "Invalid argument_attribute" );
			} break;
		}
		message += "\n\t\t" + description_;
		return message;
	}

private:
	argument_attribute         arg_attr_;
	std::string                name_;
	std::string                description_;
	std::optional<std::string> value_;
};

class parser {
public:
	parser( std::string_view prog_name_arg, std::string_view prog_description_arg )
	  : prog_name_( prog_name_arg )
	  , prog_description_( prog_description_arg )
	  , short_name_map_()
	  , long_name_map_()
	  , positional_arguments_()
	{
	}

	void add_option( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg,
	                 argument_attribute arg_attr_arg = argument_attribute::optional, value_attribute val_attr_arg = value_attribute::none );
	void add_option( char short_name_arg, std::string_view description_arg,
	                 argument_attribute arg_attr_arg = argument_attribute::optional, value_attribute val_attr_arg = value_attribute::none );
	void add_option( std::string_view long_name_arg, std::string_view description_arg,
	                 argument_attribute arg_attr_arg = argument_attribute::optional, value_attribute val_attr_arg = value_attribute::none );
	void add_positional_argument( std::string_view name_arg, std::string_view description_arg, argument_attribute arg_attr_arg );
	void parse( int argc, char* argv[] );

	std::string make_help_message() const;

private:
	std::string                                             prog_name_;
	std::string                                             prog_description_;
	std::map<char, std::shared_ptr<option_data_raw>>        short_name_map_;
	std::map<std::string, std::shared_ptr<option_data_raw>> long_name_map_;
	std::vector<positional_argument_data_raw>               positional_arguments_;
};

// =====================================================================
// Implementation

void parser::add_option( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg,
                         argument_attribute arg_attr_arg, value_attribute val_attr_arg )
{
	auto option = std::make_shared<option_data_raw>( short_name_arg, long_name_arg, description_arg, arg_attr_arg, val_attr_arg );
	if ( short_name_arg != '\0' ) {
		auto it_ret = short_name_map_.insert( std::make_pair( short_name_arg, option ) );
		if ( !it_ret.second ) {
			throw std::invalid_argument( "short_name '" + std::string( 1, short_name_arg ) + "' already exists" );
		}
	}
	if ( !long_name_arg.empty() ) {
		auto it_ret = long_name_map_.insert( std::make_pair( std::string( long_name_arg ), option ) );
		if ( !it_ret.second ) {
			throw std::invalid_argument( "long_name '" + std::string( long_name_arg ) + "' already exists" );
		}
	}
}

void parser::add_option( char short_name_arg, std::string_view description_arg, argument_attribute arg_attr_arg, value_attribute val_attr_arg )
{
	add_option( short_name_arg, "", description_arg, arg_attr_arg, val_attr_arg );
}

void parser::add_option( std::string_view long_name_arg, std::string_view description_arg, argument_attribute arg_attr_arg, value_attribute val_attr_arg )
{
	add_option( '\0', long_name_arg, description_arg, arg_attr_arg, val_attr_arg );
}

void parser::add_positional_argument( std::string_view name_arg, std::string_view description_arg, argument_attribute arg_attr_arg )
{
	positional_arguments_.emplace_back( name_arg, description_arg, arg_attr_arg );
}

std::string parser::make_help_message() const
{
	std::string help_message = "Usage: " + prog_name_;
	if ( !short_name_map_.empty() ) {
		for ( const auto& e : short_name_map_ ) {
			help_message += " " + e.second->command_line_representation();
		}
		if ( positional_arguments_.size() > 0 ) {
			help_message += " [--]";
		}
	}
	for ( const auto& e : positional_arguments_ ) {
		help_message += " " + e.command_line_representation();
	}
	help_message += "\n\n" + prog_description_ + "\n\nOptions:";
	for ( const auto& e : short_name_map_ ) {
		help_message += "\n";
		help_message += e.second->help_message();
	}
	for ( const auto& e : long_name_map_ ) {
		if ( e.second->short_name() == '\0' ) {
			help_message += "\n";
			help_message += e.second->help_message();
		}
	}
	for ( const auto& e : positional_arguments_ ) {
		help_message += "\n";
		help_message += e.help_message();
	}
	return help_message;
}

}   // namespace clap

#endif   // COMMAND_LINE_ARGUMENTS_PARSER_HPP_
