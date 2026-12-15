# Copyright 2026 Tadashi G. Takaoka
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

help:
	@echo '"make test"       run tests of libasm::tracer'
	@echo '"make flow_check" build the flow table checker test/reference uses'

.PHONY:: help test clean clean-objs

clean: clean-objs
	-rm -f $(BINS)
clean-objs:
	-rm -f *.o *.d *~ compile_commands.json

include ../../src/Makefile.arch

TESTS = test_dis_tracer

vpath %.cpp ../../tracer
vpath %.cpp ../../driver
vpath %.cpp ../../src
vpath %.cpp ../../test
vpath %.cpp ../driver
vpath %.cpp ../../cli

CXXFLAGS = -std=c++14 -Wall -O $(DEBUG_FLAGS) -DLIBASM_DEBUG_VALUE
CPPFLAGS = -I../../tracer -I../../driver -I../../cli -I../../src -I../../test -I../driver -MD -MF $@.d

OBJS_tracer = \
    dis_tracer.o dis_flow.o $(patsubst ../../tracer/%.cpp,%.o,$(wildcard ../../tracer/flow_*.cpp))
OBJS_common = \
    test_driver_helper.o test_asserter.o error_reporter.o \
    fixed64.o dec_float.o ibm_float.o ieee_float.o ti_float.o float80_base.o \
    float80_hard.o float80_soft.o str_buffer.o str_scanner.o value.o \
    text_common.o list_formatter.o value_formatter.o config_base.o formatters.o \
    reg_base.o option_base.o bin_memory.o dis_base.o dis_formatter.o dis_driver.o \
    insn_base.o value_parser.o parsers.o operators.o
ARCHS_test_dis_tracer = cdp1802 i8080 i8086 ins8070 mc68000 mc6805 mc6809 mos6502 \
    pdp8 superh tlcs90 tlcs900 tms320f tms9900 z8 z8000
OBJS_test_dis_tracer = $(OBJS_tracer) $(OBJS_common) \
    $(foreach a,$(ARCHS_test_dis_tracer),dis_$(a).o $(OBJS_$(a)))

OBJS_flow_check = flow_check.o file_reader.o bin_decoder.o bin_encoder.o intel_hex.o moto_srec.o \
    $(OBJS_tracer) $(filter-out test_%,$(OBJS_common)) \
    $(foreach a,$(ARCHS),dis_$(a).o $(OBJS_$(a)))

BINS = $(TESTS) flow_check
OBJS = $(sort $(OBJS_test_dis_tracer) $(TESTS:=.o) $(OBJS_flow_check))

-include $(OBJS:%=%.d)

define test-rule # test
test:: $(1)
	./$(1)

endef
$(eval $(foreach t,$(TESTS),$(call test-rule,$(t))))

test_dis_tracer: test_dis_tracer.o $(OBJS_test_dis_tracer)
	$(CXX) -o $@ $^
flow_check: $(OBJS_flow_check)
	$(CXX) -o $@ $^

# Local Variables:
# mode: makefile-gmake
# End:
# vim: set ft=make:
