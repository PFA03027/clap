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

#include <functional>   // for std::less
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
		if ( short_name_ == '\0' && long_name_.empty() ) {
			throw std::invalid_argument( "At least one of short_name or long_name must be provided" );
		}
		if ( short_name_ == '\0' ) {
			if ( long_name_.length() < 2 ) {
				throw std::invalid_argument( "long_name must be at least 2 characters long" );
			}
		} else {
			if ( check_first_acceptable_char( short_name_ ) ) {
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
		switch ( val_attr_ ) {
			case value_attribute::required: {
				if ( value_arg.empty() ) {
					std::string err_msg = "-" + std::string( 1, short_name_ ) + " or --" + long_name_ + " requres a value. but it's empty.";
					throw std::runtime_error( err_msg );
				}
			} break;
			case value_attribute::optional: {
			} break;
			case value_attribute::none:
			default: {
				if ( !value_arg.empty() ) {
					std::string err_msg = "-" + std::string( 1, short_name_ ) + " or --" + long_name_ + " not requres a value. but it has a value: " + std::string( value_arg );
					throw std::runtime_error( err_msg );
				}
			} break;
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

	inline static bool check_first_acceptable_char( char a )
	{
		return ( '0' <= a && a <= '9' ) || ( 'A' <= a && a <= 'Z' ) || ( 'a' <= a && a <= 'z' );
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
	argument_attribute arg_attr( void ) const noexcept
	{
		return arg_attr_;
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

	void set_value( std::string_view value_arg )
	{
		value_ = std::string( value_arg );
		return;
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
	parser( std::string_view default_command_name_arg, std::string_view command_description_arg )
	  : command_name_( default_command_name_arg )
	  , command_description_( command_description_arg )
	  , cur_command_name_( default_command_name_arg )
	  , short_name_map_()
	  , long_name_map_()
	  , positional_arguments_()
	  , parsed_positional_arguments_()
	{
	}

	void        add_option( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg,
	                        value_attribute val_attr_arg = value_attribute::none, argument_attribute arg_attr_arg = argument_attribute::optional );
	void        add_option( char short_name_arg, std::string_view description_arg,
	                        value_attribute val_attr_arg = value_attribute::none, argument_attribute arg_attr_arg = argument_attribute::optional );
	void        add_option( std::string_view long_name_arg, std::string_view description_arg,
	                        value_attribute val_attr_arg = value_attribute::none, argument_attribute arg_attr_arg = argument_attribute::optional );
	void        add_positional_argument( std::string_view name_arg, std::string_view description_arg, argument_attribute arg_attr_arg );
	std::string make_command_line_style_message() const;
	std::string make_arguments_help_message() const;
	std::string make_help_message() const;

	/**
	 * @brief Parse command line arguments
	 *
	 * @param argc Number of command line arguments
	 * @param argv Array of command line arguments
	 * @return size_t index of the first positional argument in argv, or argc if there are no positional arguments
	 * @exception std::invalid_argument if there are any invalid arguments or options
	 *
	 * @note
	 * program name is set to argv[0] if argc > 0 and argv is not nullptr. And then, it could be refered by parser::command_name() method.
	 */
	size_t parse( int argc, const char* const argv[], bool is_ignore = true );

	const std::string& command_name() const noexcept
	{
		return command_name_;
	}
	const std::string& command_description() const noexcept
	{
		return command_description_;
	}
	const std::string& current_command_name() const noexcept
	{
		return cur_command_name_;
	}

	const option_data_raw&              option( char short_name_opt ) const;
	const option_data_raw&              option( std::string_view long_name_opt ) const;
	const positional_argument_data_raw& positional_argument( std::string_view name_arg ) const;
	const std::vector<std::string>&     parsed_positional_arguments( void ) const
	{
		return parsed_positional_arguments_;
	}

private:
	void check_option_condition( void ) const;
	void check_positional_argument_condition( void ) const;

	std::string                                                          command_name_;
	std::string                                                          command_description_;
	std::string                                                          cur_command_name_;
	std::map<char, std::shared_ptr<option_data_raw>>                     short_name_map_;
	std::map<std::string, std::shared_ptr<option_data_raw>, std::less<>> long_name_map_;
	std::vector<positional_argument_data_raw>                            positional_arguments_;

	std::vector<std::string> parsed_positional_arguments_;
};

// =====================================================================
// Implementation

void parser::add_option( char short_name_arg, std::string_view long_name_arg, std::string_view description_arg,
                         value_attribute val_attr_arg, argument_attribute arg_attr_arg )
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

void parser::add_option( char short_name_arg, std::string_view description_arg, value_attribute val_attr_arg, argument_attribute arg_attr_arg )
{
	add_option( short_name_arg, "", description_arg, val_attr_arg, arg_attr_arg );
}

void parser::add_option( std::string_view long_name_arg, std::string_view description_arg, value_attribute val_attr_arg, argument_attribute arg_attr_arg )
{
	add_option( '\0', long_name_arg, description_arg, val_attr_arg, arg_attr_arg );
}

void parser::add_positional_argument( std::string_view name_arg, std::string_view description_arg, argument_attribute arg_attr_arg )
{
	positional_arguments_.emplace_back( name_arg, description_arg, arg_attr_arg );
}

std::string parser::make_command_line_style_message() const
{
	std::string help_message = command_name_;
	if ( !short_name_map_.empty() ) {
		for ( const auto& e : short_name_map_ ) {
			if ( e.second->arg_attr() == argument_attribute::required ) {
				continue;
			}
			help_message += " " + e.second->command_line_representation();
		}
		for ( const auto& e : long_name_map_ ) {
			if ( e.second->arg_attr() == argument_attribute::required ) {
				continue;
			}
			if ( e.second->short_name() != '\0' ) {
				continue;
			}
			help_message += " " + e.second->command_line_representation();
		}
		for ( const auto& e : short_name_map_ ) {
			if ( e.second->arg_attr() != argument_attribute::required ) {
				continue;
			}
			help_message += " " + e.second->command_line_representation();
		}
		for ( const auto& e : long_name_map_ ) {
			if ( e.second->arg_attr() != argument_attribute::required ) {
				continue;
			}
			if ( e.second->short_name() != '\0' ) {
				continue;
			}
			help_message += " " + e.second->command_line_representation();
		}
		if ( positional_arguments_.size() > 0 ) {
			help_message += " [--]";
		}
	}
	for ( const auto& e : positional_arguments_ ) {
		help_message += " " + e.command_line_representation();
	}
	return help_message;
}

std::string parser::make_arguments_help_message() const
{
	std::string help_message;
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

std::string parser::make_help_message() const
{
	std::string help_message = "Usage: " + make_command_line_style_message();
	help_message += "\n\n" + command_description_ + "\n\nOptions:";
	help_message += make_arguments_help_message();
	return help_message;
}

size_t parser::parse( int argc, const char* const argv[], bool is_ignore )
{
	if ( argc <= 0 || argv == nullptr ) {
		throw std::invalid_argument( "Invalid argc or argv" );
	}

	if ( argc >= 1 ) {
		cur_command_name_ = argv[0];
	}

	size_t ans_positional_index = 0;

	for ( size_t i = 1; i < static_cast<size_t>( argc ); i++ ) {
		if ( argv[i] == nullptr ) {
			throw std::invalid_argument( "argv[" + std::to_string( i ) + "] is nullptr" );
		}
		char first_char = argv[i][0];
		if ( first_char == '-' ) {
			char second_char = argv[i][1];
			if ( second_char == '-' ) {
				char third_char = argv[i][2];
				if ( third_char == '\0' ) {
					// found arguments "--" separator
					ans_positional_index = i;
					break;
				} else if ( option_data_raw::check_first_acceptable_char( third_char ) ) {
					// long option
					// pick up the end potion of long name option
					std::string_view cur_arg( &argv[i][2] );
					const auto       end_pos      = cur_arg.find_first_of( '=' );
					std::string_view cur_arg_name = ( end_pos != std::string_view::npos ) ? std::string_view( &argv[i][2], end_pos ) : std::string_view( cur_arg );
					auto             it           = long_name_map_.find( cur_arg_name );
					if ( it != long_name_map_.end() ) {
						std::string_view cur_value = ( end_pos != std::string_view::npos ) ? std::string_view( &argv[i][2 + end_pos + 1] ) : std::string_view();
						bool             ret       = it->second->try_set_value( cur_value );
						if ( !ret ) {
							std::string err_msg = std::to_string( i ) + " argument(" + argv[i] + ") is already set. ignore the value '" + std::string( cur_value ) + "'";
							if ( is_ignore ) {
								std::cerr << err_msg << std::endl;
							} else {
								throw std::runtime_error( err_msg );
							}
						}
					} else {
						std::string err_msg = std::to_string( i ) + " argument(" + argv[i] + ") is unknown option...";
						if ( is_ignore ) {
							std::cerr << err_msg << std::endl;
						} else {
							throw std::runtime_error( err_msg );
						}
					}
				} else {
					// Suspicious string..., skip parse
					std::string err_msg = std::to_string( i ) + " argument is invalid...";
					if ( is_ignore ) {
						std::cerr << err_msg << std::endl;
					} else {
						throw std::runtime_error( err_msg );
					}
				}
			} else if ( option_data_raw::check_first_acceptable_char( second_char ) ) {
				// short option(s)
				auto it = short_name_map_.find( second_char );
				if ( it != short_name_map_.end() ) {
					std::string_view cur_value( &argv[i][2] );
					bool             ret = it->second->try_set_value( cur_value );
					if ( !ret ) {
						std::string err_msg = std::to_string( i ) + " argument(" + argv[i] + ") is already set. ignore the value '";
						err_msg += cur_value;
						err_msg += "'";
						if ( is_ignore ) {
							std::cerr << err_msg << std::endl;
						} else {
							throw std::runtime_error( err_msg );
						}
					}
				} else {
					// unknown option
					std::string err_msg = std::to_string( i ) + " argument(" + argv[i] + ") is unknown option...";
					if ( is_ignore ) {
						std::cerr << err_msg << std::endl;
					} else {
						throw std::runtime_error( err_msg );
					}
				}
			} else {
				// Suspicious option..., skip parse
				std::string err_msg = std::to_string( i ) + " argument is invalid...";
				if ( is_ignore ) {
					std::cerr << err_msg << std::endl;
				} else {
					throw std::runtime_error( err_msg );
				}
			}
		} else {
			// found start of positional arguments
			ans_positional_index = i;
			break;
		}
	}
	if ( ans_positional_index > 0 ) {
		for ( size_t i = ans_positional_index; i < static_cast<size_t>( argc ); i++ ) {
			parsed_positional_arguments_.emplace_back( argv[i] );
			size_t idx = i - ans_positional_index;
			if ( idx < positional_arguments_.size() ) {
				positional_arguments_[idx].set_value( argv[i] );
			}
		}
	}

	check_option_condition();
	check_positional_argument_condition();

	return ans_positional_index;
}

const option_data_raw& parser::option( char short_name_opt ) const
{
	auto it = short_name_map_.find( short_name_opt );
	if ( it == short_name_map_.end() ) {
		throw std::invalid_argument( std::string( 1, short_name_opt ) + " is not supported option" );
	}

	return *( it->second );
}

const option_data_raw& parser::option( std::string_view long_name_opt ) const
{
	auto it = long_name_map_.find( long_name_opt );
	if ( it == long_name_map_.end() ) {
		throw std::invalid_argument( std::string( long_name_opt ) + " is not supported option" );
	}

	return *( it->second );
}

const positional_argument_data_raw& parser::positional_argument( std::string_view name_arg ) const
{
	for ( auto& e : positional_arguments_ ) {
		if ( e.name() == name_arg ) {
			return e;
		}
	}

	std::string err_msg = std::string( name_arg ) + " is not existed in the positional arguments list";
	throw std::invalid_argument( err_msg );
}

void parser::check_option_condition( void ) const
{
	for ( auto& e : short_name_map_ ) {
		if ( e.second->arg_attr() == argument_attribute::required ) {
			if ( e.second->has_value() ) {
				// PASS
			} else {
				std::string err_msg = "-" + std::string( 1, e.second->short_name() ) + " is required. but not set in command line";
				throw std::runtime_error( err_msg );
			}
		}
	}
	for ( auto& e : long_name_map_ ) {
		if ( e.second->short_name() != '\0' ) {
			continue;
		}
		if ( e.second->arg_attr() == argument_attribute::required ) {
			if ( e.second->has_value() ) {
				// PASS
			} else {
				std::string err_msg = "--" + e.second->long_name() + " is required. but not set in command line";
				throw std::runtime_error( err_msg );
			}
		}
	}
}

void parser::check_positional_argument_condition( void ) const
{
	for ( auto& e : positional_arguments_ ) {
		if ( e.arg_attr() == argument_attribute::required ) {
			if ( e.has_value() ) {
				// PASS
			} else {
				std::string err_msg = e.command_line_representation() + " is required. but it is not provided.";
				throw std::runtime_error( err_msg );
			}
		}
	}
}

}   // namespace clap

#endif   // COMMAND_LINE_ARGUMENTS_PARSER_HPP_
