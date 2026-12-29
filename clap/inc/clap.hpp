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

#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace clap {

class option_data_raw {
public:
	~option_data_raw()                                   = default;
	option_data_raw()                                    = delete;
	option_data_raw( const option_data_raw& )            = default;
	option_data_raw& operator=( const option_data_raw& ) = default;

	option_data_raw( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg )
	  : short_name_( short_name_arg )
	  , long_name_( long_name_arg )
	  , description_( description_arg )
	{
		if ( short_name_arg == '\0' && long_name_.empty() ) {
			throw std::invalid_argument( "At least one of short_name or long_name must be provided" );
		}
		if ( short_name_arg == '\0' ) {
			if ( long_name_.length() < 2 ) {
				throw std::invalid_argument( "long_name must be at least 2 characters long" );
			}
		} else {
			if ( ( 'A' <= short_name_arg && short_name_arg <= 'Z' ) || ( 'a' <= short_name_arg && short_name_arg <= 'z' ) ) {
			} else {
				throw std::invalid_argument( "short_name must be a letter(a-z or A-Z)" );
			}
		}
	}
	option_data_raw( char short_name_arg, std::string_view description_arg )
	  : option_data_raw( short_name_arg, "", description_arg )
	{
	}
	option_data_raw( std::string_view long_name_arg, std::string_view description_arg )
	  : option_data_raw( '\0', long_name_arg, description_arg )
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
	std::string long_name() noexcept
	{
		return long_name_;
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

private:
	char                       short_name_;
	std::string                long_name_;
	std::string                description_;
	std::optional<std::string> value_;
};

class potional_argument_data_raw {
public:
	~potional_argument_data_raw()                                              = default;
	potional_argument_data_raw()                                               = delete;
	potional_argument_data_raw( const potional_argument_data_raw& )            = default;
	potional_argument_data_raw& operator=( const potional_argument_data_raw& ) = default;

	potional_argument_data_raw( std::string_view name_arg, std::string_view description_arg )
	  : name_( name_arg )
	  , description_( description_arg )
	{
		if ( name_.empty() ) {
			throw std::invalid_argument( "name must be provided" );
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

private:
	std::string                name_;
	std::string                description_;
	std::optional<std::string> value_;
};

class parser {
public:
	parser( std::string_view prog_name_arg, std::string_view prog_description_arg )
	  : prog_name_( prog_name_arg )
	  , prog_description_( prog_description_arg )
	{
	}

private:
	std::string prog_name_;
	std::string prog_description_;
};

}   // namespace clap

#endif   // COMMAND_LINE_ARGUMENTS_PARSER_HPP_
