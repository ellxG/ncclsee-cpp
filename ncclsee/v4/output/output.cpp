#include "output.hpp"

#include "printer.hpp"

namespace ncclsee::v4::output {

static std::unique_ptr<Printer> printer_ptr;

void write_event(const EventBase *event) {
    if (not printer_ptr) {
        const auto json_path =
            std::filesystem::path(details::NCCLSEE_OUTPUT_PATH) /
            (details::NCCLSEE_OUTPUT_FILE + ".json");
        const auto csv_path =
            std::filesystem::path(details::NCCLSEE_OUTPUT_PATH) /
            (details::NCCLSEE_OUTPUT_FILE + ".csv");

        printer_ptr =
            std::make_unique<Printer>(json_path, csv_path, NCCLSEE_OUTPUT_MODE);
    }

    printer_ptr->write_event(event);
}

} // namespace ncclsee::v4::output