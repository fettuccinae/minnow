#include "byte_stream.hh"
#include "debug.hh"

using namespace std;

ByteStream::ByteStream( uint64_t capacity )
  : capacity_( capacity ), stream_(), t_pushed_( 0 ), t_popped_( 0 ), s_closed_( false )
{}

// Push data to stream, but only as much as available capacity allows.
void Writer::push( string data )
{
  // Your code here (and in each method below)
  int a_cap = available_capacity();
  int d_cap = data.size();
  for ( int i = 0; i < min( a_cap, d_cap ); i++ ) {
    stream_.push_back( data[i] );
    t_pushed_++;
  }
  //   debug( "Writer::push({}) not yet implemented", data );
}

// Signal that the stream has reached its ending. Nothing more will be written.
void Writer::close()
{
  s_closed_ = true;
  //   debug( "Writer::close() not yet implemented" );
}

// Has the stream been closed?
bool Writer::is_closed() const
{
  //   debug( "Writer::is_closed() not yet implemented" );
  return s_closed_;
}

// How many bytes can be pushed to the stream right now?
uint64_t Writer::available_capacity() const
{
  //   debug( "Writer::available_capacity() not yet implemented" );
  return capacity_ - stream_.size();
}

// Total number of bytes cumulatively pushed to the stream
uint64_t Writer::bytes_pushed() const
{
  //   debug( "Writer::bytes_pushed() not yet implemented" );
  return t_pushed_; // Your code here.
}

// Peek at the next bytes in the buffer -- ideally as many as possible.
// It's not required to return a string_view of the *whole* buffer, but
// if the peeked string_view is only one byte at a time, it will probably force
// the caller to do a lot of extra work.
string_view Reader::peek() const
{
  //   debug( "Reader::peek() not yet implemented" );

  if ( stream_.size() < 1 ) {
    return {};
  }
  return string_view( &stream_.front(), 1 );
}

// Remove `len` bytes from the buffer.
void Reader::pop( uint64_t len )
{
  //   debug( "Reader::pop({}) not yet implemented", len );
  for ( int i = 0; i < (int)len; i++ ) {
    if ( stream_.size() <= 0 ) {
      break;
    } else {
      stream_.pop_front();
      t_popped_++;
    }
  }
}

// Is the stream finished (closed and fully popped)?
bool Reader::is_finished() const
{
  //   debug( "Reader::is_finished() not yet implemented" );
  if ( stream_.size() <= 0 && s_closed_ == true ) {
    return true;
  }
  return false; // Your code here.
}

// Number of bytes currently buffered (pushed and not popped)
uint64_t Reader::bytes_buffered() const
{
  //   debug( "Reader::bytes_buffered() not yet implemented" );
  return stream_.size(); // Your code here.
}

// Total number of bytes cumulatively popped from stream
uint64_t Reader::bytes_popped() const
{
  //   debug( "Reader::bytes_popped() not yet implemented" );
  return t_popped_; // Your code here.
}
