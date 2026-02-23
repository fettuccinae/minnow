#include "reassembler.hh"
#include "debug.hh"
#include "vector"

using namespace std;

void Reassembler::insert( uint64_t first_index, string data, bool is_last_substring )
{
  //   debug( "unimplemented insert({}, {}, {}) called", first_index, data, is_last_substring );
  if ( is_last_substring ) {
    eof_recv_ = true;
    eof_idx_ = first_index + data.size();
  }

  uint64_t capacity_end = next_idx_ + output_.writer().available_capacity();

  if ( first_index >= capacity_end || first_index + data.size() <= next_idx_ ) {
    if ( eof_recv_ && next_idx_ == eof_idx_ ) {
      output_.writer().close();
    }
    return;
  }
  if ( first_index < next_idx_ ) {
    data.erase( 0, next_idx_ - first_index );
    first_index = next_idx_;
  }
  if ( first_index + data.size() >= capacity_end ) {
    data.resize( capacity_end - first_index );
  }
  if ( data.empty() ) {
    if ( eof_recv_ && next_idx_ == eof_idx_ ) {
      output_.writer().close();
      return;
    }
  }
  uint64_t start = first_index;
  uint64_t end = first_index + data.size();

  auto it = segments_.lower_bound( start );
  if ( it != segments_.begin() )
    --it;

  // Collect overlaps
  vector<pair<uint64_t, string>> to_merge;

  while ( it != segments_.end() ) {
    uint64_t seg_start = it->first;
    uint64_t seg_end = seg_start + it->second.size();

    if ( seg_end < start ) {
      ++it;
      continue;
    }

    if ( seg_start > end )
      break;

    start = min( start, seg_start );
    end = max( end, seg_end );

    to_merge.push_back( *it );
    ++it;
  }

  // Build merged segment
  string merged( end - start, '\0' );

  // Copy new data
  copy( data.begin(), data.end(), merged.begin() + ( first_index - start ) );

  // Copy old segments
  for ( auto& [seg_start, seg_data] : to_merge ) {
    copy( seg_data.begin(), seg_data.end(), merged.begin() + ( seg_start - start ) );
    segments_.erase( seg_start );
  }

  // Insert final merged segment
  segments_[start] = merged;

  // Try writing contiguous data
  while ( true ) {
    auto write_it = segments_.find( next_idx_ );
    if ( write_it == segments_.end() )
      break;

    output_.writer().push( write_it->second );
    next_idx_ += write_it->second.size();
    segments_.erase( write_it );
  }

  // EOF check
  if ( eof_recv_ && next_idx_ == eof_idx_ ) {
    output_.writer().close();
  }
}

// How many bytes are stored in the Reassembler itself?
// This function is for testing only; don't add extra state to support it.
uint64_t Reassembler::count_bytes_pending() const
{
  uint64_t total = 0;
  for ( const auto& [_, segment] : segments_ ) {
    total += segment.size();
  }
  return total;
}
