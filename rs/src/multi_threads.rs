pub trait Sine: Copy + Clone + Send + Sync {
    fn sin(&self) -> Self;
}

pub fn sin_seq<T: Sine>(v: &[T]) -> Vec<T> {
    v.iter().map(|x| x.sin()).collect()
}

pub fn sin_par<T: Sine>(v: &[T]) -> Vec<T> {
    let n = std::thread::available_parallelism().map_or(1, |n| n.get());
    let chunk_size = v.len().div_ceil(n);

    let mut result = Vec::with_capacity(v.len());

    std::thread::scope(|s| {
        v.chunks(chunk_size)
            .zip(result.chunks_mut(chunk_size))
            .for_each(|(in_chunk, out_chunk)| {
                s.spawn(move || {
                    in_chunk
                        .iter()
                        .zip(out_chunk.iter_mut())
                        .for_each(|(x, y)| {
                            *y = x.sin();
                        });
                });
            });
    });

    result
}
