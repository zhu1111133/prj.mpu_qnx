#!/usr/bin/env python3
# MIT License
#
# Copyright (c) 2020 Michael Rossner
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

# parse fsm-files of SMC generator to create diagrams
# check these pages for useof  state machine UML
#    * https://en.wikipedia.org/wiki/UML_state_machine#Guard_conditions
#    * https://sparxsystems.com/resources/tutorials/uml2/state-diagram.html

import re, subprocess, os, json, argparse, copy, shutil, sys, platform, datetime

__scriptVersion__ = '2.4'

class FiniteStateMachine(object):
    def __init__(self, path):
        self.name = ''
        self.path = path
        self.initial = None
        self.states = dict()
        self.root_states = list()
        with open(path, 'r') as file:
            self.__parse(file)
        self.default_state = self.states[self.initial]['defaultTransition']['nextState']

    def __parse(self, input):
        '''Parse the FSM file.'''

        insideActionBlock = False
        insideEventBlock = False
        currentState = None

        for line in input.readlines():
            # ignore comments
            if re.search("^\s*//", line):
                continue

            # find header
            reg = re.search("^\s*FSMName\s+(\w+)", line, re.IGNORECASE)
            if reg:
                self.name = reg.group(1)
                continue

            reg = re.search("^\s*Initial\s+(\w+)", line, re.IGNORECASE)
            if reg:
                self.initial = reg.group(1)
                continue

            # find root state
            reg = re.search(f'^\s*\(\s*{self.initial}\s*\)', line)
            if reg:
                currentState = self.__add_state(self.initial)
                continue

            # find substate of already known states
            state_names = list(self.states.keys())
            for base_state_name in state_names:
                reg = re.search(f'^\s*(\w*)\s*:\s*{base_state_name}', line)
                if reg:
                    currentState = self.__add_state(reg.group(1), base_state_name)

            # find entry/exit actions and default states
            if not insideActionBlock:
                reg = re.search("^\s*\[\s*", line)
                if reg:
                    insideActionBlock = True
            else:
                reg = re.search("^\s*\]\s*", line)
                if reg:
                    insideActionBlock = False

                reg = re.search("^\s*entry\s+(\w+)", line)
                if reg:
                    currentState['entryFunctions'].append(reg.group(1))

                reg = re.search("^\s*exit\s+(\w+)", line)
                if reg:
                    currentState['exitFunctions'].append(reg.group(1))

                reg = re.search("^\s*Default\s+(\w+)\s+\{([\w\s]*)\}", line, re.IGNORECASE)
                if reg:
                    currentState['defaultTransition'] = {
                        'event' : '',
                        'nextState' : reg.group(1),
                        'guards' : [],
                        'eventsSend' : [],
                        'actions' : reg.group(2).split()
                    }

            # find events
            if not insideEventBlock:
                reg = re.search("^\s*\{\s*", line)
                if reg:
                    insideEventBlock = True
            else:
                reg = re.search("^\s*\}\s*", line)
                if reg:
                    insideEventBlock = False

                reg = re.search("^\s*(\w*)\s+\*\s+\{([\w\s]*)\}\s+\{([\w\s]*)\}\s+\{([\w\s]*)\}", line)
                if reg:
                    currentState['transitions'].append({
                        'event'      : reg.group(1),
                        'nextState'  : None,
                        'guards'     : reg.group(2).split(),
                        'eventsSend' : reg.group(3).split(),
                        'actions'    : reg.group(4).split()
                    })

                reg = re.search("^\s*(\w*)\s+(\w+)\s+\{([\w\s]*)\}\s+\{([\w\s]*)\}\s+\{([\w\s]*)\}", line)
                if reg:
                    currentState['transitions'].append({
                        'event'      : reg.group(1),
                        'nextState'  : reg.group(2),
                        'guards'     : reg.group(3).split(),
                        'eventsSend' : reg.group(4).split(),
                        'actions'    : reg.group(5).split()
                    })

    def __add_state(self, name, base = None):
        '''Add a new empty state object to the state dict.'''

        self.states[name] = {
            'name': name,
            'basestate': base,
            'entryFunctions': [],
            'exitFunctions': [],
            'defaultTransition': None,
            'transitions' : [],
            'substates' : []
        }
        if base:
            self.states[base]['substates'].append(name)
        else:
            self.root_states.append(name)

        return self.states[name]

class PlantUmlDiagram(object):
    def __init__(self, fsm):
        self.fsm = fsm

    def create(self, out_path, show_all, show_actions, show_guards, show_transitions):
        with open(out_path, 'w') as file:
            file.write(
                f"@startuml\n"
                f"' generated file\n"
                f"' command:\n"
                f"'     {' '.join(sys.argv)}\n"
                f"' version:\n"
                f"'     {__scriptVersion__}\n"
                f"' datetime:\n"
                f"'     {str(datetime.datetime.now())}\n"
            )

            self.__write_states(file, self.fsm.root_states, show_all, show_actions, show_guards, show_transitions)
            file.write('@enduml\n')

    def __write_states(self, out, state_names, show_all, show_actions, show_guards, show_transitions, indent = ''):
        for state_name in sorted(state_names):
            out.write(f'{indent}state {state_name} {{\n')

            state = self.fsm.states[state_name]

            self.__write_states(out, state['substates'], show_all, show_actions, show_guards, show_transitions, indent + '   ')

            if state['defaultTransition'] and state['defaultTransition']['nextState']:
                out.write(f"{indent}   [*] --> {state['defaultTransition']['nextState']}\n")

            if show_actions or show_all:
                for ef in state['entryFunctions']:
                    out.write(f'{indent}   {state_name} : entry / {ef}()\n')
                for ef in state['exitFunctions']:
                    out.write(f'{indent}   {state_name} : exit / {ef}()\n')

            for transition in state['transitions']:
                if transition['nextState']:
                    out.write(f"{indent}   {state_name} --> {transition['nextState']} : {transition['event']}")
                else:
                    out.write(f"{indent}   {state_name} : {transition['event']}")

                if transition['guards'] and (show_guards or show_all):
                    transitions = [ '{}()'.format(t) for t in transitions['guards'] ]
                    out.write('[' + ' '.join(transitions) + ']')

                if transition['actions'] and (show_transitions or show_all):
                    actions = [ '{}()'.format(a) for a in transitions['actions'] ]
                    out.write(' / ' + ' '.join(actions))

                out.write('\n')
            out.write(indent + '}\n\n')

    def run(self, input_path, additional_parameters = None):
        # Check whether plantuml is installed
        if 'Linux' == platform.system():
            if not shutil.which('plantuml'):
                sys.exit('Program plantuml does not exist. Please install it.\nSee https://plantuml.com/download')
            if not subprocess.check_output('plantuml -testdot', stderr=subprocess.STDOUT, shell=True):
                sys.exit('Program plantuml cannot find "dot". Please install it.')

        additionalArgs = ''
        if additional_parameters:
            additionalArgs = "-" + " -".join(additional_parameters)
        if 'Linux' == platform.system():
            subprocess.run(["plantuml", input_path, additionalArgs])

class UnitTest(object):
    def __init__(self, fsm):
        self.fsm = fsm

        self.dir_path = os.path.join('tests', 'VRTE_UT', 'src-gen', self.fsm.name + '_UT')
        self.cpp_path = os.path.join(self.dir_path, self.fsm.name + '_UT.cpp')
        self.cmake_path = os.path.join(self.dir_path, 'CMakeLists.txt')

        script_dir = os.path.dirname(os.path.realpath(__file__))
        self.cpp_template = open(os.path.join(script_dir, 'fsm', 'fsmunittest.cpp.template'), 'r').read()
        self.cmake_template = open(os.path.join(script_dir, 'fsm', 'CMakeLists.template'), 'r').read()

        # We can insert some data right away.
        self.cmake_template = self.cmake_template.replace('{{YEAR}}', str(datetime.datetime.today().year))
        self.cmake_template = self.cmake_template.replace('{{FSM_NAME}}', self.fsm.name)
        self.cmake_template = self.cmake_template.replace('{{FSM_PATH}}', self.fsm.path)

        self.cpp_template = self.cpp_template.replace('{{YEAR}}', str(datetime.datetime.today().year))
        self.cpp_template = self.cpp_template.replace('{{FSM_NAME}}', self.fsm.name)
        self.cpp_template = self.cpp_template.replace('{{FSM_PATH}}', self.fsm.path)
        self.cpp_template = self.cpp_template.replace('{{UT_PATH}}', self.cpp_path)

    def create(self):
        # Create a list of all events
        all_events = set()
        for state in self.fsm.states.values():
            for transition in state['transitions']:
                all_events.add(transition['event'])

        assert_streq = 'ASSERT_STREQ(body_event.getStateName(), "{state_name}");'

        # MOCK_METHODS
        self.cpp_template = self.cpp_template.replace('{{MOCK_METHODS}}', '\n    '.join(self.__create_mock_methods()))

        # TEST_CLASSES
        classes = list()
        for state in self.fsm.states.values():
            # Skip states that transition by default
            if state['defaultTransition']:
                continue
            classes.append(self.__create_ut_class(state))
        self.cpp_template = self.cpp_template.replace('{{TEST_CLASSES}}', '\n'.join(sorted(classes)))

        # TEST_CASES
        test_cases = list()
        for state_name, state in self.fsm.states.items():
            # Skip states that transition by default
            if state['defaultTransition']:
                continue
            for transition in self.__transitions(state):
                test_cases.append(self.__create_fixture(state_name, state, transition))
        self.cpp_template = self.cpp_template.replace('{{TEST_CASES}}', '\n'.join(sorted(test_cases)))

        # ALL_EVENT_CALLS_ON_FSMSTATE
        calls = [f'fsmState.{e}(body, m_behaviour, nullptr);' for e in all_events]
        self.cpp_template = self.cpp_template.replace('{{ALL_EVENT_CALLS_ON_FSMSTATE}}', '\n    '.join(sorted(calls)))

        os.makedirs(self.dir_path, exist_ok=True)

        print(f'Creating {self.cpp_path}')
        with open(self.cpp_path, 'w', encoding='utf-8') as out:
            out.write(self.cpp_template)

        print(f'Creating {self.cmake_path}')
        with open(self.cmake_path, 'w', encoding='utf-8') as out:
            out.write(self.cmake_template)

    def __create_mock_methods(self):
        mock_method_action = 'MOCK_METHOD1({name}, void(void*));'
        mock_method_guard  = 'MOCK_METHOD1({name}, bool(void*));'

        mocks = set()
        for state in self.fsm.states.values():
            for f in state['entryFunctions']:
                mocks.add(mock_method_action.format(name = f))
            for f in state['exitFunctions']:
                mocks.add(mock_method_action.format(name = f))
            for t in state['transitions']:
                for g in t['guards']:
                    mocks.add(mock_method_guard.format(name = g))
                for a in t['actions']:
                    mocks.add(mock_method_action.format(name = a))
        return sorted(mocks)

    def __create_ut_class(self, state):
        '''Create test class for a state'''

        # Find a path from default state to state under test
        path = self.__bfs(self.fsm.default_state, state['name'])
        # print(f'Path from {self.fsm.default_state} to {state["name"]}: {str(path)}')

        expect_call = 'EXPECT_CALL(m_behaviour, {function}).Times({times});'
        expect_call_return_true = 'EXPECT_CALL(m_behaviour, {function}).Times({times}).WillRepeatedly(::testing::Return(true));'
        accept_event = 'm_fsm->acceptEvent({fsm_name}::FsmEvent::{event}, 0);'

        # Walk the found path in order to extract events and expected method calls
        actions = list()
        expects = list()
        guards = list()
        events = list()

        previous_state = self.fsm.default_state
        for f in self.fsm.states[previous_state]['entryFunctions']:
            expects.append(expect_call.format(function = f, times = 1))

        for state_name, transition in path:
            events.append(accept_event.format(fsm_name = self.fsm.name, event = transition['event']))
            guards.extend(transition['guards'])
            actions.extend(transition['actions'])
            for f in self.fsm.states[state_name]['entryFunctions']:
                expects.append(expect_call.format(function = f, times = 1))
            for f in self.fsm.states[previous_state]['exitFunctions']:
                expects.append(expect_call.format(function = f, times = 1))
            previous_state = state_name

        counted_guards = { i : guards.count(i) for i in guards }
        for guard, guard_repetition in counted_guards.items():
            expects.append(expect_call_return_true.format(function = guard, times = guard_repetition))

        counted_actions = { i : actions.count(i) for i in actions }
        for action, action_repetition in counted_actions.items():
            expects.append(expect_call.format(function = action, times = action_repetition))

        return (
            'class {fsm_name}_{state_name}_UT : public ::testing::Test\n'
            '{{\n'
            'public:\n'
            '    void SetUp() override\n'
            '    {{\n'
            '        // Expect calls for entering the state.{expects}\n'
            '\n'
            '        // Create fsm and initialize\n'
            '        {fsm_name}::Fsm* fsm{{nullptr}};\n'
            '        ASSERT_TRUE({fsm_name}::Fsm::createFSM(&fsm, &m_behaviour));\n'
            '        m_fsm.reset(fsm);\n'
            '\n'
            '        // Transition to state under test{init_calls}\n'
            '\n'
            '        ASSERT_STREQ(m_fsm->getStateName(), "{state_name}");\n'
            '    }}\n'
            '\n'
            'protected:\n'
            '    std::shared_ptr<{fsm_name}::Fsm> m_fsm;\n'
            '    FsmBehaviourMock m_behaviour;\n'
            '}};\n'
        ).format(
            fsm_name = self.fsm.name,
            state_name = state['name'],
            expects = ''.join(['\n        ' + e for e in expects]),
            init_calls = ''.join(['\n        ' + e for e in events])
        )

    def __bfs(self, start, target):
        '''Breadth-first-search over FSM

        Returns the found path or exits the program.
        The found path consists of tuples of state-name and transition object.
        '''

        # print(f'bfs: {start} -> {target}')

        if start == target:
            return list()

        queue = [( start, list() )]
        visited = set([start])

        while queue:
            state, path = queue.pop(0)

            for transition in self.__transitions(self.fsm.states[state]):
                next_state = transition['nextState']
                if not next_state:
                    continue

                if next_state not in visited:
                    visited.add(next_state)
                    next_path = list(path)
                    next_path.append((next_state, transition))

                    if transition['nextState'] == target:
                        return next_path
                    else:
                        queue.append(( next_state, next_path ))

        sys.exit(f'No path found from {start} to {target}')

    def __transitions(self, state):
        '''Get all transitions of a state

        This includes the transitions of its parent class when there is not a specialized
        transition defined in this state.
        '''

        ret = list(state['transitions'])
        if state['basestate']:
            for baseTransition in self.fsm.states[state['basestate']]['transitions']:
                # Check if this state does not already have the same event defined.
                found = False
                for t in state['transitions']:
                    if t['event'] == baseTransition['event']:
                        found = True
                        break
                if not found:
                    ret.append(baseTransition)
        return ret

    def __create_fixture_base(self, state_name, state, transition, guard_check_fails):
        arranges = list()

        assert_streq = 'ASSERT_STREQ(m_fsm->getStateName(), "{state_name}");'
        expect_call = 'EXPECT_CALL(m_behaviour, {function}).Times({times});'
        expect_call_return = 'EXPECT_CALL(m_behaviour, {function}).Times({times}).WillRepeatedly(::testing::Return({ret}));'
        accept_event = 'm_fsm->acceptEvent({fsm_name}::FsmEvent::{event}, 0);'
        expect_times = 1
        guard_return = 'true'

        if guard_check_fails:
            expect_times = 0
            guard_return =  'false'

        state_change_description = ''
        if transition['nextState']:
            next_state_name = transition['nextState']
            for f in self.fsm.states[next_state_name]['entryFunctions']:
                arranges.append(expect_call.format(function = f, times = expect_times))
            for f in state['exitFunctions']:
                arranges.append(expect_call.format(function = f, times = expect_times))
            if guard_check_fails:
                state_change_description = 'guard_check_fails_no_action'
                next_state_name = state_name
            else:
                state_change_description = next_state_name
        else:
            next_state_name = state_name
            if guard_check_fails:
                state_change_description = 'guard_check_fails_no_action'
            else:
                state_change_description = 'unchanged'

        for guard in transition['guards']:
            arranges.append(expect_call_return.format(function = guard, times = 1, ret = guard_return))
            if guard_check_fails:
                break; #rest of the guards are skipped in the case the first guard evaluates to false
                #as all guards are joined using AND operator
        for action in transition['actions']:
            arranges.append(expect_call.format(function = action, times = expect_times))

        return (
            'TEST_F({fixture_name}, {case_name})\n'
            '{{\n'
            '    // arrange{arranges}\n'
            '\n'
            '    // act\n'
            '{acts}\n'
            '\n'
            '    // assert\n'
            '{asserts}\n'
            '}}\n'
        ).format(
            fixture_name = f'{self.fsm.name}_{state_name}_UT',
            case_name = f'{state_name}_onEvent_{transition["event"]}_{state_change_description}',
            arranges = ''.join(['\n    ' + a for a in sorted(arranges)]),
            acts = '    ' + accept_event.format(fsm_name = self.fsm.name, event = transition['event']),
            asserts = '    ' + assert_streq.format(state_name = next_state_name)
        )

    def __create_fixture(self, state_name, state, transition):
        fixture = self.__create_fixture_base(state_name, state, transition, False)
        if transition['guards']:
            fixture = fixture + self.__create_fixture_base(state_name, state, transition, True)
        return fixture

def main(args):
    print(f'Input: {args.input}')

    fsm = FiniteStateMachine(args.input)
    if args.verbose: print(json.dumps(fsm.states, sort_keys=True, indent=2))

    # PlantUML generation
    if args.plantuml:
        uml = PlantUmlDiagram(fsm)

        out_path = args.input.replace('.fsm', '.plantuml')
        print(f'Creating {out_path} ...')
        uml.create(out_path, args.plantuml_show_all, args.plantuml_show_actions, args.plantuml_show_guards, args.plantuml_show_transitions)

        if args.plantuml_image:
            print(f'Creating plantuml image ...')
            uml.run(out_path, args.plantuml_parameters)

    # Unittest generation
    if args.unittest:
        ut = UnitTest(fsm)
        ut.create()

def parse_arguments():
    '''Read arguments from commandline'''

    parser = argparse.ArgumentParser(prog='fsm_parser', description="parses SMC description files and generates PlantUML files.", epilog="Requirements: * plantuml via 'sudo apt-get install plantuml'")
    parser.add_argument('input', help='Path to input file')

    parser.add_argument('--version', action='version', version='%(prog)s ' + __scriptVersion__)
    parser.add_argument('-v', '--verbose', help="activates debug output", action="store_true")

    parser.add_argument('-p', '--plantuml', help='Create plantuml diagram', action='store_true')
    parser.add_argument('-a', '--plantuml-show-all', dest='plantuml_show_all', help='show all element in PlantUML == -e -g -t', action='store_true')
    parser.add_argument('-e', '--plantuml-show-actions', dest='plantuml_show_actions', help='show entry and exit actions in PlantUML', action='store_true')
    parser.add_argument('-g', '--plantuml-show-guards', dest='plantuml_show_guards', help='show guard conditions in PlantUML', action='store_true')
    parser.add_argument('-t', '--plantuml-show-transitions', dest='plantuml_show_transitions', help='show transition actions in PlantUML', action='store_true')
    parser.add_argument('-i', '--plantuml-image', dest='plantuml_image', help='run plantUML to generate a picture graph', action='store_true')
    parser.add_argument('-x', '--plantuml-parameters', dest='plantuml_parameters', nargs=1, action='store', type=str, help='pass extra parameter to plantuml. e.g. "tsvg teps"')

    parser.add_argument('-u', '--unit-test', dest='unittest', help='Generate Unit Tests', action='store_true')

    return parser.parse_args()

if __name__ == '__main__':
    main(parse_arguments())
