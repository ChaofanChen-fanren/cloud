#include "Channel.h"

namespace cloud::net {

void Channel::HandleEvents(int ready_events) {
    if ((ready_events & EVENT_HUP) && !(ready_events & EVENT_IN) && close_callback_) {
        close_callback_();
    }

    if ((ready_events & EVENT_ERR) && error_callback_) {
        error_callback_();
    }

    if ((ready_events & EVENT_IN) && read_callback_) {
        read_callback_();
    }

    if ((ready_events & EVENT_OUT) && write_callback_) {
        write_callback_();
    }
}

} // namespace cloud::net
