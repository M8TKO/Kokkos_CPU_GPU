#include "Kokkos_Core.hpp"
#include <type_traits>
#include <iostream>
#include <chrono>
#include <thread>

template <typename ExecSpace>
constexpr void fence() {
    ExecSpace().fence();
}

template <typename ExecSpace>
class ViewWrapper {

    public:

        using view_t = Kokkos::View<double*, ExecSpace>;
        using host_view_t = typename view_t::HostMirror;
        const int N;

        static void init_view(view_t dv, int N) {

            Kokkos::parallel_for( "init_view", Kokkos::RangePolicy<ExecSpace>(0, N), KOKKOS_LAMBDA(const int i) {
                double x = i * 0.001;
                for (int k = 0; k < 1000; ++k) {
                    x = x * 1.0000001 + 0.5;
                    x = Kokkos::sin(x) + Kokkos::cos(x);
                }
                dv(i) = x;
             }
            );
        }

        ViewWrapper(const int N) : N(N), device_view("device_wrapper_view", N) {
            init_view(device_view, N);
            std::cout << "Initialized a view for execution space " << ExecSpace::name() << " with size " << N << "\n";
        }

        void printView() const {
            for (int i = 0; i < N; ++i) {
                std::cout << host_view(i) << " ";
            }
            std::cout << "\n";
        }


        auto get_device_view(){ return device_view;}

        auto get_host_device_view() {return host_view;}

        void host_to_device() { Kokkos::deep_copy(device_view, host_view);}

        void device_to_host() { Kokkos::deep_copy(host_view, device_view); }

    private:

        view_t device_view;
        host_view_t host_view = Kokkos::create_mirror_view(device_view);
};



// template <typename ExecSpace>
// auto makePolicy(const int N) {
//     if constexpr (std::is_same_v<ExecSpace, Kokkos::DefaultExecutionSpace>)
//     {
//         return //some policy
//     } else {
//         return //somepolicy
//     }
// }

int main() {
    Kokkos::initialize();
    {
        auto startGPU = std::chrono::high_resolution_clock::now();
        ViewWrapper<Kokkos::DefaultExecutionSpace> w1(1e7);

        auto startCPU = std::chrono::high_resolution_clock::now();
        ViewWrapper<Kokkos::DefaultHostExecutionSpace> w2(1e5);
        fence<Kokkos::DefaultHostExecutionSpace>();
        auto endCPU = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsedCPU = endCPU - startCPU;
        std::cout << "CPU work took " << elapsedCPU.count() << " s\n";

        fence<Kokkos::DefaultExecutionSpace>();
        auto endGPU = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsedGPU = endGPU - startGPU;
        std::cout << "GPU work took " << elapsedGPU.count() << " s\n";
    }
    Kokkos::finalize();
}
