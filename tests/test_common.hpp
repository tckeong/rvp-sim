#ifndef TEST_COMMON_HPP
#define TEST_COMMON_HPP

#include <cassert>
#include <vector>
#include <print>
#include <functional>
#include <vector>
#include <memory>

#include "machine.hpp"
#include "clock_phase.hpp"
#include "pipeline_types.hpp"
#include "pipeline.hpp"

#include "fetch.hpp"
#include "decode.hpp"
#include "execute.hpp"
#include "mem_access.hpp"
#include "writeback.hpp"
#include "functional.hpp"

#define TEST_OUTPUT_START(s)                                                                       \
    std::print("==================================================\n");                            \
    std::print("Test {}:\n", s);

#define TEST_OUTPUT_END(s)                                                                         \
    std::print("\nEnd of Test {}\n", s);                                                           \
    std::print("==================================================\n\n");

enum class TestStatus { Success, Failure };
struct TestResult {
    TestStatus      status;
    PipelinePayload payload;

    TestResult(TestStatus status)
        : status(status),
          payload() {};
    TestResult(TestStatus status, PipelinePayload payload)
        : status(status),
          payload(payload) {};
};

template <typename F = std::function<PipelinePayload(Machine *, ClockPhase)>>
class TestCommon
{
public:
    TestCommon() = delete;
    TestCommon(Machine *machine)
        : machine(machine) {};

    void set_test_functions(std::vector<F> test_functions)
    {
        this->test_functions = test_functions;
    }

    TestResult set_memory(const std::vector<u8> &data, u32 start_addr)
    {
        MachineStatus mstatus = machine->set_memory(data, start_addr);

        if (mstatus.state == MachineState::Halted) {
            std::print("Error happened while setting memory: {}\n", mstatus.error_message());
            return TestResult(TestStatus::Failure);
        }

        return TestResult(TestStatus::Success);
    }

    TestResult reset(const std::vector<u8> &data, u32 start_addr, u32 pc_value)
    {
        TestResult result = this->reset_memory(data, start_addr);

        if (result.status == TestStatus::Failure) {
            return result;
        }

        result = this->reset_cpu(pc_value);
        return result;
    }

    TestResult run_single_instruction()
    {
        PipelinePayload payload;

        for (size_t i = 0; i < test_functions.size(); i++) {
            for (auto &test_function : test_functions) {
                payload = test_function(machine, ClockPhase::RisingEdge);

                if (payload.state == PipelineState::Fault) {
                    auto error_message = machine->cpu.error_message();
                    std::print("Error happened while executing test function: {}\n", error_message);

                    return TestResult(TestStatus::Failure, payload);
                }
            }

            for (auto &test_function : test_functions) {
                payload = test_function(machine, ClockPhase::FallingEdge);

                if (payload.state == PipelineState::Fault) {
                    auto error_message = machine->cpu.error_message();
                    std::print("Error happened while executing test function: {}\n", error_message);

                    return TestResult(TestStatus::Failure, payload);
                }
            }
        }

        return TestResult(TestStatus::Success, payload);
    }

    TestResult run_until_eop()
    {
        PipelinePayload pipeline_payload;

        while (1) {
            pipeline_payload = pipeline_tick(machine);
            std::print("Payload: {}\n", pipeline_payload.to_string());

            if (pipeline_payload.is_end()) {
                break;
            }
        }

        if (pipeline_payload.state == PipelineState::Fault) {
            auto error_message = machine->cpu.error_message();
            std::print("Error happened while executing test function: {}\n", error_message);

            return TestResult(TestStatus::Failure, pipeline_payload);
        }

        return TestResult(TestStatus::Success, pipeline_payload);
    }

private:
    Machine       *machine;
    std::vector<F> test_functions;

    TestResult reset_memory(const std::vector<u8> &data, u32 start_addr)
    {
        MachineStatus mstatus = machine->set_memory(data, start_addr);

        if (mstatus.state == MachineState::Halted) {
            std::print("Error happened while resetting memory: {}\n", mstatus.error_message());
            return TestResult(TestStatus::Failure);
        }

        return TestResult(TestStatus::Success);
    }

    TestResult reset_cpu(u32 pc_value)
    {
        machine->cpu.set_pc(pc_value);
        return TestResult(TestStatus::Success);
    }
};

#endif /* TEST_COMMON_HPP */