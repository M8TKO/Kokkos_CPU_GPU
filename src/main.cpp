#include "Kokkos_Core.hpp"
#include <type_traits>
#include <iostream>

template <typename ExecSpace>
class ViewWrapper {

    public:

        using view_t = Kokkos::View<double*, ExecSpace>;
        using host_view_t = typename view_t::HostMirror;
        const int N;

        static void init_view(view_t dv, int N) {
        Kokkos::parallel_for(
            "init_view",
            Kokkos::RangePolicy<ExecSpace>(0, N),
            KOKKOS_LAMBDA(const int i) {
                dv(i) = i;
            }
        );
        ExecSpace().fence();
        }

        ViewWrapper(const int N) : N(N), device_view("device_wrapper_view", N) {
            std::cout << "ViewWrapper for exec space "
                    << ExecSpace::name()
                    << " created with size " << N << "\n";
            init_view(device_view, N);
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
        ViewWrapper<Kokkos::DefaultExecutionSpace> w(10);
        w.printView();
        ViewWrapper<Kokkos::DefaultHostExecutionSpace> z(10);
        z.printView();
    }
    Kokkos::finalize();

    return 0;
}